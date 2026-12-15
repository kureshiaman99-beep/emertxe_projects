#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>
#include "types.h" // Contains user defined types
#include<string.h>
/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    /* Source Image info */
    char *src_image_fname;//To store the source file name/
    FILE *fptr_src_image;//to store the sorce file/

    /* Secret File Info */
    char *secret_fname;//To store the secrete file name/
    FILE *fptr_secret;//to store the secret file/
    uint secret_file_size_ext;
  
    long size_secret_file;
    char *extn;//secret file extension
    /* Stego Image Info */
    char *stego_image_fname;//To store output file name/
    FILE *fptr_stego_image;//To store the output file/
    char fout_name[200];
    char *fout_extn;
    char *temp__data;
} DecodeInfo;

//perform decoding 
Status do_decode(DecodeInfo *deInfo);

//read and validate decode arguments
Status read_and_validate_decode_args(char *argv[], DecodeInfo *deInfo);

//open file for decoding
Status open_files_decode(DecodeInfo *deInfo);

//decode magic string
Status decode_magic_string(DecodeInfo *deInfo);

//decode data from image
Status decode_data_from_image(DecodeInfo *deInfo,int len,FILE *fptr_stego_image);

Status decode_byte_from_lsb(DecodeInfo *deInfo,char *output_buffer,int ind);

int decode_size_of_secret_file_extn(FILE *fptr_stego_image, DecodeInfo *deInfo);

int decode_size_lsb(DecodeInfo *deInfo,char *output_buffer,int size);

Status decode_secret_file_size(FILE *fptr_stego_image,DecodeInfo *deInfo);

Status decode_secret_file_data(long int size_secret_file,FILE *fptr_stego_image,DecodeInfo *deInfo);
#endif