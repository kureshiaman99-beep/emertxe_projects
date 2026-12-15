#include <stdio.h>
#include "encode.h"
#include "types.h"
#include"common.h"
#include<string.h>
/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
 // Validate conditions of files
 Status read_and_validate_encode_args(char *argv[],EncodeInfo * encInfo)
{
    // Validate source image file (must be .bmp)
    if(strstr(argv[2],".bmp")!=NULL)
    {
        encInfo->src_image_fname=argv[2];
    }
    else
    {
        return e_failure;
    }
    // Validate secret file
    if(argv[3]==NULL){
        return e_failure;
    }
    else if((strstr(argv[3],".txt")!=NULL)||(strstr(argv[3],".c")!=NULL)||(strstr(argv[3],".sh")!=NULL))
    {   
        encInfo->extn=strstr(argv[3],".");
        encInfo->secret_fname=argv[3];
    }
    else
    {
        return e_failure;
    }
    // Validate stego image filename
    if(argv[4]==NULL)
    {
        encInfo->stego_image_fname="stago.bmp";
    }
    else
    {
        if(strstr(argv[4],".bmp")==NULL)
        {
            return e_failure;
        }
        else
        {
            encInfo->stego_image_fname=argv[4];
        }
    }
return e_success;
}
/* 
 * Open all necessary files: source image, secret file, and stego image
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

    
    return e_success;
}
/*
 * Check if the source image has enough capacity to store the secret data
 */
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file=get_file_size(encInfo->fptr_secret);//
    // Required capacity calculation: header + magic string + extn size + extn + secret file size + secret data
    if(encInfo->image_capacity>(54+(2*8)+(4*8)+(4*8)+(4*8)+(encInfo->size_secret_file*8)))
    {
        return e_success;
    }
    else
    {
        e_failure;
    }
}
/*
 * Copy the 54-byte BMP header from source image to stego image
 */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    fseek(fptr_src_image,0, SEEK_SET);
    char header[54];
    if(fread(header,sizeof(char),54,fptr_src_image)!=54)
        return e_failure;
    if(fwrite(header,sizeof(char),54,fptr_dest_image)!=54)
        return e_failure;
    return e_success;
}
/*
 * Copy the remaining (non-encoded) image data from source to stego image
 */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{   
    char rem_data;
    while(fread(&rem_data,sizeof(char),1,fptr_src) > 0)
    {
        
        fwrite(&rem_data,sizeof(char),1,fptr_dest);
    }
    return e_success;     
}
/*
 * Encode the full secret file content into the image
 */
Status encode_secret_file_data(EncodeInfo *encInfo)
{  
    int size=encInfo->size_secret_file;
    
    char data[size];
    fread(data,sizeof(char),size,encInfo->fptr_secret);
    for(int i=0;i<size;i++)
    {
        encode_data_to_image(&data[i],encInfo->size_secret_file,encInfo->fptr_src_image,encInfo->fptr_stego_image);
    }
    return e_success;
}
/*
 * Encode the size of the secret file extension (ex: ".txt" -> size 4)
 */
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
  
   return encode_size_of_secret_file_extn(file_size,encInfo->fptr_src_image,encInfo->fptr_stego_image);

}
/*
 * Encode the secret file extension into the image
 */
Status encode_secret_file_extn( char *file_extn, EncodeInfo *encInfo)
{
    
    return encode_data_to_image(file_extn,strlen(file_extn),encInfo->fptr_src_image,encInfo->fptr_stego_image);
}
/*
 * Encode an integer (size) into 32 bits (LSB of 32 bytes)
 */
Status encode_size_lsb(int data_lsb,char *image_buffer,int size)
{
   
    for(int i=0;i<size;i++)
    {
        int msb_bit=(data_lsb>>(31-i)&1);
        image_buffer[i] = (image_buffer[i] & ~1) | msb_bit;
    }
    return e_success;
}
/*
 * Encode the given secret data into the image using LSB method
 */
Status encode_data_to_image(char *data_secret, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{   
    char buffer[8]; 

    for(int i=0;i<size;i++)
    {
        if(fread(buffer,sizeof(char),8,fptr_src_image)!=8)
        {
            return e_failure;
        }
        encode_byte_to_lsb(data_secret[i],buffer);
        if (fwrite(buffer, sizeof(char), 8, fptr_stego_image) != 8) 
        { 
            return e_failure; 
        }
    }
     return e_success;
}
/*
 * Encode the size of the secret file extension into the image
 */
Status encode_size_of_secret_file_extn(uint filesize,FILE *fptr_src_image,FILE *fptr_stego_image)
{
    
    char buffer_secret[32];
    fread(buffer_secret,sizeof(char),32,fptr_src_image);
    encode_size_lsb(filesize,buffer_secret,32);
    fwrite(buffer_secret, sizeof(char),32,fptr_stego_image);
    return e_success;
}
/*
 * Encode a single byte into the LSBs of 8 bytes
 */
Status encode_byte_to_lsb(char data_lsb, char *image__buffer)
{
    for(int i=0;i<8;i++)
    {   
        int msb_bit=(data_lsb>>(7-i))&1;
        image__buffer[i]=((image__buffer[i]>>1)<<1)|msb_bit;
    }
    return e_success;
}
/*
 * Encode the predefined magic string into the image
 */
Status encode_magic_string( char *magic__string, EncodeInfo *encInfo)
{
    int length=strlen(magic__string);
    return encode_data_to_image(magic__string,length,encInfo->fptr_src_image,encInfo->fptr_stego_image);
}
/*
 * Get size of a file (in bytes)
 */

uint get_file_size(FILE *fptr_secret)
{   
    fseek(fptr_secret,0,SEEK_END);
    uint size_secret=ftell(fptr_secret);
    fseek(fptr_secret,0,SEEK_SET);
    return size_secret;
}
/*
 * Get BMP image capacity (width * height * 3)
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

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
 //  Encoding logic  and the all the conditions are right or not

Status do_encoding(EncodeInfo *encInfo)
{
    if(open_files(encInfo)==e_success)
    {
        printf("We have open all files successfully\n");
    }
    else
    {
        printf("All Files are not open\n");
        return e_failure;
    }
    if(check_capacity(encInfo)==e_success)
    {
        printf("We have checked capacity sucessfully\n");
    }
    else
    {
        printf("capacity is not suffiencient\n");
        return e_failure;
    }
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image )==e_success)
    {
        printf("We have copied bmp header successfully\n");
    }
    else
    {   
        printf("bmp header not copied\n");
        return e_failure;
    }
   
    if(encode_magic_string(MAGIC_STRING,encInfo)==e_success)
    {
        printf("We have encoded magic string sucessfully\n");
    }
    else
    {
        printf("Magic string is not encoded\n");
        return e_failure;
    }
    if(encode_size_of_secret_file_extn(strlen(encInfo->extn),encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
    {
        printf("We have encoded size of secret file extension sucessfully\n");
    }
    else
    {
        printf("Secret file extension is  not encoded\n");
        return e_failure;
    }
    if(encode_secret_file_extn(encInfo->extn,encInfo)==e_success)
    {
        printf("We have encoded secret file extension successfully\n");
    }
    else
    {
        printf("Secret file extension is not Encoded\n");
        return e_failure;
    }
    if(encode_secret_file_size(encInfo->size_secret_file,encInfo)==e_success)
    {
        printf("We have encoded secret file size is successfully\n");
    }
    else
    {
        printf("Secret file size is not Encoded\n");
        return e_failure;
    }
    if(encode_secret_file_data(encInfo)==e_success)
    {
        printf("We have encoded secret file data sucessfully\n");
    }
    else{
        printf("Secret file data is not Encoded\n");
        return e_failure;
    }
    if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
    {
        printf("We have copied remaining  data successfully\n");
    }
    else
    {
        printf("remaining data not copied\n");
    }
    return e_success;
}