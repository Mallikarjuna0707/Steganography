#include<stdio.h>
#include<string.h>
#include "types.h"
#include "encode.h"
#include "decode.h"
#include "common.h"

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e")==0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)
    {
        return e_decode;
    }
    else if(strcmp(argv[1],"--")==0)
    {
        return e_help;
    }
    return e_unsupported;
}

int main(int argc,char *argv[])
{
    if (argc < 2)
    {
        printf("Usage:\n");
        printf("./a.out -e <source.bmp> <secret_file> [stego.bmp]\n");
        printf("./a.out -d <stego.bmp>\n");
        return 1;
    }

    OperationType res=check_operation_type(argv);

    if(res==e_encode)
    {
        EncodeInfo encinfo;
        if (argc < 4)
        {
            printf("Usage: ./a.out -e source.bmp secret.txt [stego.bmp]\n");
            return 1;
        }
        if((read_and_validate_argvs(argv,&encinfo))==e_success)
        {
            //Do encoding
            if(do_encoding(&encinfo)==e_failure)
            {
                printf("Encoding process failed\n");
                return 0;
            }
            else
            {
                printf("Encoding completed successfully\n");
                return 0;
            }
        }
        else
        {
            printf("Encoding process failed\n");
            return 0;
        }
    }

    else if(res==e_decode)
    {
         DecodeInfo decInfo;

        if (argc < 3)
        {
            printf("Usage:\n");
            printf("./a.out -d <stego.bmp> [output_file]\n");
            return 1;
        }

        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            if (do_decoding(&decInfo) == e_success)
            {
                printf("Decoding completed successfully\n");
            }
            else
            {
                printf("Decoding failed\n");
            }
        }
        else
        {
            printf("Invalid arguments\n");
        }
    }
    else if(res==e_help)
    {
        printf("Usage:\n");
        printf("./a.out -e <source.bmp> <secret_file> [stego.bmp]\n");
        printf("./a.out -d <stego.bmp>\n");
    }
    return 0;
}