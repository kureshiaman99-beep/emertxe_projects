#include <stdio.h>
#include<string.h>
#include<stdlib.h>
#include "encode.h"
#include "types.h"
#include "decode.h"
#include"common.h"
// Function to validate decode arguments and fill DecodeInfo structure
Status read_and_validate_decode_args(char *argv[],DecodeInfo * deInfo)
{
    // Validate if the source image file has a .bmp extension
    if(strstr(argv[2],".bmp")!=NULL)
    {
        deInfo->src_image_fname=argv[2];
        
    }
    else
    {
        return e_failure;
    }
    // Check if output filename is provided or not
    if(argv[3]==NULL)
    {
        // If not provided, default output file name
        strcpy(deInfo->fout_name,"output");
    }
    else
    {
        // Copy output filename till '.' or '\0'
        
        int i = 0;
        while (argv[3][i]  != '.' && argv[3][i] != '\0')
        {
            deInfo->fout_name[i] = argv[3][i]; 
            i++; 
        } 
            deInfo->fout_name[i] = '\0';
    }
    return e_success;
}
// Function to open stego image file for decoding
Status open_files_decode(DecodeInfo *deInfo)
{
    // Open the stego image file in read mode
    deInfo->fptr_stego_image=fopen(deInfo->src_image_fname,"r");
    if (deInfo->fptr_stego_image == NULL)
    {
    	printf("failed to open");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", deInfo->src_image_fname);

    	return e_failure;
    }
    // Skip the BMP header (first 54 bytes)
    fseek(deInfo->fptr_stego_image,54,SEEK_SET);
    return e_success;
}
// Function to decode magic string from image
Status decode_magic_string(DecodeInfo *deInfo)
{
    int len=strlen(MAGIC_STRING);

    // Decode magic string of known length
    decode_data_from_image(deInfo,len,deInfo->fptr_stego_image);

    // Compare the decoded string with the expected MAGIC_STRING
    if(strcmp(deInfo->temp__data,MAGIC_STRING)==0)
        return e_success;
    else
        return e_failure;
}


// Function to decode secret file's actual data and write it to output file
Status decode_secret_file_data(long int size__secret_file,FILE * fptr_stego_image,DecodeInfo *deInfo)
{
    // Decode the actual secret data
    if (decode_data_from_image(deInfo, size__secret_file, fptr_stego_image) != e_success) {
        return e_failure;
    }

    // Open output file for writing secret data
    FILE *fptr_output = fopen(deInfo->fout_name, "w");
    if (!fptr_output) {
        printf("file is failed to open\n");
        return e_failure;
    }

    // Write the decoded secret data
    fwrite(deInfo->temp__data, sizeof(char), size__secret_file, fptr_output);
    fclose(fptr_output);

    // Free the temporary memory
    free(deInfo->temp__data);
    
    return e_success;
}
// Function to decode size of the secret file
Status decode_secret_file_size(FILE *fptr_stego_image,DecodeInfo *deInfo)
{   
   // Decode the secret file size from image
    deInfo->size_secret_file=decode_size_of_secret_file_extn(fptr_stego_image,deInfo);
    
    return e_success;
}

// Function to decode extension of the secret file (e.g. .txt, .c, etc.)
Status decode_secret_file_extn(uint secret_file_size_ext,FILE *fptr_stego_image,DecodeInfo *deInfo)
{   
    // Decode the extension string
    decode_data_from_image(deInfo,secret_file_size_ext,deInfo->fptr_stego_image);
    deInfo->fout_extn=deInfo->temp__data;

    // Append the decoded extension to output file name
    int j=0;
    for(int i=strlen(deInfo->fout_name);i<strlen(deInfo->fout_name)+deInfo->secret_file_size_ext;i++)
    {   
        deInfo->fout_name[i]=deInfo->fout_extn[j++];
    }
    // Null-terminate the final file name
    deInfo->fout_name[6+deInfo->secret_file_size_ext+1]='\0';
    

     // Verify extension size
    if(strlen(deInfo->fout_extn)==deInfo->secret_file_size_ext){
        return e_success;
    }
    else{
        return e_failure;
    }
}

// Function to decode 32-bit size from LSB bits
int decode_size_lsb(DecodeInfo *deInfo,char *output_buffer,int size)
{   
    uint file_size=0;
    // Read size bit-by-bit from 32 LSBs
    for(int i=0;i<size;i++)
    {
        file_size=(file_size<<1)|(output_buffer[i]&1);
    }

   return file_size;
}
// Function to decode 32 bits from stego image for size info
int decode_size_of_secret_file_extn(FILE *fptr_stego_image, DecodeInfo *deInfo)
{
    char buffer[32];
    // Read 32 bytes for size info
    if(fread(buffer,sizeof(char),32,fptr_stego_image)!=32)
    {   
        printf("size of secret file is failed to decode\n");
        return e_failure;
    }
   
    // Decode size from buffer
    return decode_size_lsb(deInfo,buffer,sizeof(buffer));
   
}

// Function to decode one byte from 8 LSBs
Status decode_byte_from_lsb(DecodeInfo *deInfo,char *output_buffer,int ind)
{    
    char lsb_bit = 0;
    // Extract byte from 8 bits
    for(int i=0;i<8;i++)
    {   
        
        lsb_bit= (lsb_bit<< 1) | (output_buffer[i] & 1);
    }
    deInfo->temp__data[ind]=(char)lsb_bit;
   
    return e_success;
}
// Function to decode multiple bytes from stego image
Status decode_data_from_image(DecodeInfo *deInfo,int len,FILE *fptr_stego_image)
{   
    // Allocate memory to hold decoded data
    deInfo->temp__data=malloc(len+1);
    if(!deInfo->temp__data){
        return e_failure;
    }
    char buffer[8];
    for(int i=0;i<len;i++)
    {   
        int res;
        if((res=fread(buffer,sizeof(char),8,fptr_stego_image))!=8)
        {   
            free(deInfo->temp__data);
            return e_failure;
        }
       
        decode_byte_from_lsb(deInfo,buffer,i);
    }
    deInfo->temp__data[len]='\0';
    return e_success;
}


// Master function to perform decoding steps

Status do_decode(DecodeInfo *deInfo)
{
    // Step 1: Open required files
    if(open_files_decode(deInfo)==e_success)
    {
        printf("We have open all file sucessfully\n");
    }
    else
    {
        printf("Files are not open\n");
        return e_failure;
    }
    // Step 2: Decode Magic String
    if(decode_magic_string(deInfo)==e_success)
    {
        printf("We have decode magic string successfully\n");
    }
    else{
        printf("Magic string is not decoded\n");
        return e_failure;
    }
    // Step 3: Decode secret file extension size
    if(deInfo->secret_file_size_ext=decode_size_of_secret_file_extn(deInfo->fptr_stego_image,deInfo))
    {
        printf("We have decoded secret file extension size successfully\n");
        
    }
    else{
        printf("Secret file extension size not decoded \n");
    }
    // Step 4: Decode secret file extension
    if(decode_secret_file_extn(deInfo->secret_file_size_ext,deInfo->fptr_stego_image,deInfo)==e_success)
    {
        printf("We have decoded secret file extension sucessfully\n");
        //printf("file size is %s\n",deInfo->fout_extn);
    }
    else{
        printf("Secret file extension not decoded\n");
    }
    // Step 5: Decode secret file size
    if(decode_secret_file_size(deInfo->fptr_stego_image,deInfo)==e_success)
    {
        printf("We have decoded secret file size\n");
    }
    else{
        printf("Secret file size is not decoded\n");
        return e_failure;
    }
    // Step 6: Decode secret file data
    if(decode_secret_file_data(deInfo->size_secret_file,deInfo->fptr_stego_image,deInfo)==e_success)
    {
        printf("We have decoded secret file data sucessfully\n");
    }
    else{
        printf("Secret file data is not decoded\n");
    }
    return e_success;
}