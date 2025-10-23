#include <stdio.h>
#include "encode.h"
#include "types.h"
#include "decode.h"
#include <string.h>

int main(int argc, char* argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;
    uint img_size;
    if(argc < 4)
    {
        printf("Invalid input");
        return 1;
    }
    else
    {
        OperationType res = check_operation_type(argv);
        {
            if(res == e_encode)
            {
                Status ret = read_and_validate_encode_args(argv,&encInfo);
                {
                    if (ret == e_success)
                    {
                        printf("encoding mode opened\n");
                        do_encoding(&encInfo);
                    }
                }
            }
            else if(res == e_decode)
            {
                Status ret = read_and_validate_decode_args(argv,&decInfo);
                {
                    if(ret == e_success)
                    {
                        printf("decoding mode opened\n");
                        do_decoding(&decInfo);
                    }
                }
            }
            else
            {
                printf("Unsupporetd arguments , Please provide Valid Arguments\n ");
            }
        }
    }
}

OperationType check_operation_type(char* argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else
    {
         return e_unsupported;
    }   
}
     
    Status read_and_validate_encode_args(char* argv[], EncodeInfo *encInfo)
    {
        if(strstr(argv[2], ".bmp")==0)
        {
            return e_failure;
        }
        else{
            encInfo -> src_image_fname = argv[2];
        }
        if(strstr(argv[3], ".txt") == 0)
        {
            return e_failure;
        }
        else
        {
           strcpy (encInfo -> extn_secret_file,".txt");
            encInfo -> secret_fname = argv[3];
        }
        if(argv[4] == NULL)
        {
            // FILE *dptr = fopen("stego.bmp","");
            encInfo -> stego_image_fname = "stego.bmp";
            return e_success;
        }
        else
        {
            if(strstr(argv[4] , ".bmp")==0)
            {
                return e_failure;
            }
            else{
                encInfo -> stego_image_fname = argv[4];
                return e_success;
            }

        }
    }
 

