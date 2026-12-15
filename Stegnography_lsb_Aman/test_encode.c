#include <stdio.h>
#include "encode.h"
#include "types.h"
#include"decode.h"
int main(int argc,char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo deInfo;
    //checking command line arguments
    if(argc>=3)
    {
    if(e_encode==check_operation_type(argv))
    {   
        printf("You have selecting the encoding\n");
        if(e_success== read_and_validate_encode_args(argv,&encInfo))
        {
            printf("Read and validate encode arguments are successful\n");
        }
        else
        {
            printf("Read and validate encode arguments are failed\n");
        }
        if(do_encoding(&encInfo)==e_success)
        {
            printf("We have encoded the secret file into image is completed successfully\n");
        }
        else
        {
            printf("Secret file not encoded into image\n");
        }
    }
    else if(e_decode==check_operation_type(argv))
    {   
        printf("You have selecting the decoding\n");
        if(e_success== read_and_validate_decode_args(argv,&deInfo))
        {
            printf("Read and validate encode arguments are successful\n");
        }
        else
        {
            printf("Read and validate encode arguments are failed\n");
        }
        if(do_decode(&deInfo)==e_success)
        {
            printf("We have decoded the secret file from image is completed successfully\n");
        }
        else
        {
            printf("Secret file from image is not decoded\n");
        }
    }
    }
    else
    {
        printf("CLA is failed\n");
    }
    return 0;
}
OperationType check_operation_type(char *argv[])
{
    if(0==strcmp("-e",argv[1]))
    {
        return e_encode;
    }
    else if(0==strcmp("-d",argv[1]))
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}