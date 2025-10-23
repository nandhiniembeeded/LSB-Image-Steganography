#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"
#include <stdlib.h>
/* Function Definitions */
static unsigned char ch;

/* Step 1: Read and vidate command line arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strstr (argv[2],".bmp"))
    {
        decInfo->stego_image_fname = argv[2];
        decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
        if (decInfo->fptr_stego_image == NULL)
        {
            perror("fopen");
            fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
            return e_failure;
        }
        if(argv[3] == NULL)
        {
            strcpy(decInfo->output_file,"Output");
            return e_success;
        }
        else
        {
            strcpy(decInfo->output_file,strtok(argv[3], "."));
            return e_success;
        }
    }
    else
    {
        return e_failure;
    }
}

/* Step 2: Main decoding controller */
Status do_decoding(DecodeInfo *decInfo)
{
    printf("Decoding started...\n");

    /* Step 3: Skip BMP header */
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    char* arr = malloc(1*sizeof(char));
    if (decode_magic_string(arr,decInfo) == e_success)
    {
        printf("Magic String is decoded successfully..\n");
        if (decode_secret_file_extn_size(decInfo) == e_success)
        {
            printf("Secret file extension size is decoded successfully..\n");
            if (decode_secret_file_extn(arr,decInfo) == e_success)
            {
                printf("Secret file extension is decoded successfully..\n");
                if (decode_secret_file_size(decInfo) == e_success)
                {
                    printf("Secret file Size is decoded successfully..\n");
                    if (decode_secret_file_data(arr,decInfo) == e_success)
                    {
                        printf("Secret file data is decoded successfully..\n");
                        if(closing_decode_file(decInfo) == e_success)
                        {
                            printf("\nDecoding Completed Successfully!\n");
                            free(arr);
                            return e_success;
                        }
                    }
                }

            }

        }
        
    }
    free(arr);
    return e_failure;
}

/* Step 4: Decode magic string */
Status decode_magic_string(char* arr,DecodeInfo *decInfo)
{
    printf("Decoding Magic String...\n");
    arr = realloc(arr,strlen(MAGIC_STRING)*sizeof(char));
    decode_data_from_image(arr, strlen(MAGIC_STRING), decInfo->fptr_stego_image);
    strcpy(decInfo->magic_string,arr);
    if(strcmp(decInfo->magic_string,MAGIC_STRING) == 0)
    {
        printf("Magic string matched Successfully\n");
        return e_success;
    }
    else{
        printf("Magic string Mismatched. \n");
        return e_failure;
    }
}
/* Step 5: Decode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char size_buffer[32];
    int size = 0;
    fread(size_buffer,1, 32, decInfo->fptr_stego_image);
    decode_size_from_lsb(size_buffer,&size);
    decInfo->secret_file_extn_size = size;
    return e_success;
}
/* Step 4: Decode secret file extension */
Status decode_secret_file_extn(char* arr, DecodeInfo *decInfo)
{
    arr = realloc(arr,decInfo->secret_file_extn_size*sizeof(char));
    decode_data_from_image(arr,decInfo->secret_file_extn_size,decInfo->fptr_stego_image);
    strcpy(decInfo->extn_secret_file,arr);
    strcat(decInfo->output_file,decInfo->extn_secret_file);
    return e_success;
}
/* Step 4: Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char size_buffer[32];
    int size = 0;
    fread(size_buffer,1, 32, decInfo->fptr_stego_image);
    decode_size_from_lsb(size_buffer,&size);
    decInfo->output_file_size = size;
    return e_success;
}
/* Step 4: Decode secret file data */
Status decode_secret_file_data(char* arr,DecodeInfo *decInfo)
{
    arr = realloc(arr, decInfo->output_file_size*sizeof(char));
    decode_data_from_image(arr, decInfo->output_file_size, decInfo->fptr_stego_image);
    decInfo->fptr_output =fopen(decInfo->output_file,"w");
    if(decInfo->fptr_output == NULL)
    {
        printf("Failed to open Output File.\n");
        return e_failure;
    }
    for(int i = 0; i < decInfo->output_file_size; i++)
    {
        fprintf(decInfo->fptr_output,"%c",arr[i]);
    }
    return e_success;
}
/*close files*/
Status closing_decode_file(DecodeInfo *decInfo)
{
    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);
    return e_success;
}
/* Helper Function: Decode data from image */
Status decode_data_from_image(char *arr, int size, FILE *fptr_stego_image)
{
    char buffer[8];
    for(int i=0;i<size;i++)
    {
        fread(buffer, 1, 8, fptr_stego_image);
        decode_byte_from_lsb(buffer);
        arr[i] = ch;
    }

}
/* Helper Function: Decode one byte (character) from 8 LSBs */
Status decode_byte_from_lsb(char *data)
{
    ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch = ch | ((data[i] & 1 ) << (7-i));
    }
}
/*Helper Function: Decode 4 bytes (size) from 32 LSBs*/
Status decode_size_from_lsb(char *size_buffer,int* size)
{
    int s =0;
    for(int i=0;i<32;i++)
    {
        s = s | ((size_buffer[i] & 1) << (31-i));
    }
    *size = s;
}

