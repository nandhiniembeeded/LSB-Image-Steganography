#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include<string.h>

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);
    
    rewind(fptr_image);
    // Return image capacity
    return width * height * 3;//3 = RGB
    //rewind file offset(beautiful.bmp)
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
    if( open_files(encInfo) == e_success)
    {
        printf("Open file's are done");
        if( check_capacity(encInfo) == e_success)
        {
            printf("checK capacity is done\n");

            if(copy_bmp_header(encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_success)
            {
                printf("Header copied Sucessfully\n");
                if(encode_magic_string(MAGIC_STRING, encInfo) == e_success)
                {
                    printf("Magic String encoded Succesfully!\n");
                    if(encode_secret_file_extn_size(encInfo->extn_secret_file,encInfo) == e_success)
                    {
                        printf("Secret File Extension encoded succesfully\n");
                         if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success)
                        {
                            printf("Secret File Extension encoded successfully\n");
                            if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
                            {
                                printf("Secret File Size encoded successfully\n");
                                if (encode_secret_file_data(encInfo) == e_success)
                                {
                                    printf("Secret File Data encoded successfully\n");
                                    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
                                    {
                                        printf("Remaining data copied successfully\n\n");
                                        printf("Encoding Completed Succesfully!..\n");
                                        return e_success;
                                    }
                                    //printf("Encoding  completed Succesfully!..\n");
                                }

                            }
                        }
                    }
                }
                
            }

        }
        //printf("Encoding  completed Succesfully!..\n");
    }
    printf("Encoding  completed Succesfully!..\n");
    
    
} 
Status check_capacity(EncodeInfo *encInfo)
{
    //To get the size of beautiful.bmp
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    //To get the secret_file_size
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if (encInfo->image_capacity > (54 + ((2 + 4 + 4 + 4 + encInfo->size_secret_file) * 8)))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0 , SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);          
    return size;
}

Status copy_bmp_header( FILE *fptr_scr_image, FILE *fptr_dest_image)
{
    char header_size[54];
    //To read 54 bytes from scr_image using fread()
    fread(header_size,1,54,fptr_scr_image);
    //TO write 54 bytes from to dest_image using fwrite()
    fwrite(header_size,1,54,fptr_dest_image);
    return e_success;
}

Status encode_magic_string(const char*magic_string, EncodeInfo *encInfo)
{
    return encode_data_to_image(MAGIC_STRING,strlen(MAGIC_STRING), encInfo->fptr_src_image, encInfo->fptr_stego_image);
    
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[8];
    for(int i=0;i<size;i++)
    {
        fread(image_buffer,1,8,fptr_src_image);
        encode_byte_to_lsb(data[i],image_buffer);
        fwrite(image_buffer,1,8,fptr_stego_image);
    }
    return e_success;

}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0;i<8;i++)
    {
    //1.get msb bit of data
    unsigned char ch1= image_buffer[i] & ~(1);

     //2.clear lsb bit of image_buffer[i]
    unsigned char ch2 = ((data >> (7-i)) & 1);

     //3.set the get bit in lsb of image buffer[i]
    image_buffer[i]=ch1 |ch2;
    
    }
    return e_success;
}

Status encode_secret_file_extn_size(const char *file_extn, EncodeInfo *encInfo)
{
    char image_buffer[32];
    fread(image_buffer,1,32,encInfo->fptr_src_image);
    encode_size_to_lsb(strlen(file_extn),image_buffer);
    fwrite(image_buffer, 1, 32, encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    // Encode the actual extension (like ".txt")
    return encode_data_to_image((char *)file_extn, strlen(file_extn),
        encInfo->fptr_src_image, encInfo->fptr_stego_image);
}


Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];

    // Read 32 bytes from source image
    fread(image_buffer, 1, 32, encInfo->fptr_src_image);

    // Encode the size into LSBs
    encode_size_to_lsb(file_size, image_buffer);

    // Write the modified buffer into stego image
    fwrite(image_buffer, 1, 32, encInfo->fptr_stego_image);

    return e_success;
}


Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;

    // Read one byte at a time from the secret file
    while (fread(&ch, 1, 1, encInfo->fptr_secret) == 1)
    {
        // Encode this byte into the image
        if (encode_data_to_image(&ch, 1, encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
        {
            fprintf(stderr, "ERROR: Failed while encoding secret file data\n");
            return e_failure;
        }
    }
    return e_success;
}


Status encode_size_to_lsb(int size, char *image_buffer)
{
    for(int i=0;i<32;i++)
    {
    //1.get msb bit of size
    unsigned int ch1= image_buffer[i] & ~(1);

    //2.clear lsb bit of image_buffer[i]
    unsigned int ch2 = ((size >> (31-i)) & 1);

    //3.set the get bit in lsb of image buffer[i]
    image_buffer[i]=ch1 |ch2;
    }
    return e_success;
}
/* Copy remaining image bytes from src to stego image after encoding */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer;  // temporary buffer
    size_t bytesRead;

    // Keep reading from src until EOF and write to dest
    while ((bytesRead = fread(&buffer, 1, sizeof(buffer), fptr_src)) > 0)
    {
        fwrite(&buffer, 1, 1, fptr_dest);
    }
    fclose(fptr_src);
    fclose(fptr_dest);

    return e_success;
}

