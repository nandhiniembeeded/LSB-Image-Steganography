#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types
#include<stdio.h>

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct 
{

    char *stego_image_fname; // input stego image
    FILE *fptr_stego_image; 
    char output_file[30];  //to store decoded output
    FILE *fptr_output;
    char magic_string[3];       // store decoded magic string
    char extn_secret_file[MAX_FILE_SUFFIX]; // store extension
    long size_secret_file;      // store secret file size
    uint  secret_file_extn_size;
    long output_file_size;


} DecodeInfo;


/* Decode function prototype */

/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *decInfo);

/* Store Magic String */
Status decode_magic_string( char* arr,DecodeInfo *decInfo);

/* decode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* decode secret file extenstion */
Status decode_secret_file_extn(char* arr,  DecodeInfo *decInfo);

/* decode secret file size */
Status decode_secret_file_size( DecodeInfo *decInfo);

/* decode secret file data*/
Status decode_secret_file_data(char *arr, DecodeInfo *decInfo);

/* Close files */
Status closing_decode_file(DecodeInfo *decInfo);

/* decode function, which does the real encoding */
Status decode_data_from_image(char *arr, int size, FILE *fptr_stego_image);

/* decode a byte from LSB of image data array */
Status decode_byte_from_lsb(char* data);

/* decode size from lsb */
Status decode_size_from_lsb(char *size_buffer,int* size);
#endif
