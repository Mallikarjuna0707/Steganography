#include<stdio.h>
#include<string.h>
#include "types.h"
#include "encode.h"
#include "common.h"

Status read_and_validate_argvs(char *argv[],EncodeInfo *encinfo)
{
    /*Evaluating the argv[2]*/
    char *i_ext=strrchr(argv[2],'.');
    if(i_ext && strcmp(i_ext,".bmp")==0)
    {
        encinfo->source_fname=argv[2];
    }
    else
    {
        printf("Only BMP files are supported\n");
        return e_failure;
    }

    /*Evaluating the argv[3]*/
    char *s_ext=strrchr(argv[3],'.');
    if(s_ext == NULL)
    {
        perror("Error : ");
        return e_failure;
    }

    encinfo->secret_fname=argv[3];
    strcpy(encinfo->extn_secret_file,s_ext);

    /*Evaluating the argv[4]*/
    if(argv[4]!=NULL)
    {
        char *d_ext=strrchr(argv[4],'.');
        if(d_ext && strcmp(d_ext,".bmp")==0)
        {
            encinfo->stego_fname=argv[4];
        }
        else
        {
            return e_failure;
        }
        return e_success;
    }
    else
    {
        encinfo->stego_fname="stego.bmp";
    }
    return e_success;
}

uint get_image_bmp_size(FILE *source_fptr,EncodeInfo *encinfo)
{
    uint width,height;
    short bpp;

    //Seek to 18th byte
    fseek(source_fptr,18,SEEK_SET);

    //Read width
    fread(&width,sizeof(int),1,source_fptr);
    printf("width = %u\n",width);

    //Read height
    fread(&height,sizeof(int),1,source_fptr);
    printf("height = %u\n",height);

    //Seek to 28th byte
    fseek(source_fptr,28,SEEK_SET);
    
    //Read pixcel
    fread(&bpp,sizeof(short),1,source_fptr);
    printf("bpp = %u\n",bpp);

    encinfo->bits_per_pixel = bpp / 8;//number of bytes per pixcel

    return width * height * encinfo->bits_per_pixel;
}


Status Open_files(EncodeInfo *encinfo)
{
    //Open source file name
    encinfo->source_fptr = fopen(encinfo->source_fname,"rb");
    //Do error handling
    if((encinfo->source_fptr)==NULL)
    {
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encinfo->source_fname);
    	return e_failure;
    }

    //Open secret file name
    encinfo->secret_fptr = fopen(encinfo->secret_fname,"rb");
    //Do error handling
    if((encinfo->secret_fptr)==NULL)
    {
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encinfo->secret_fname);
    	return e_failure;
    }

    //Open stego[dupicate] file name
    encinfo->stego_fptr = fopen(encinfo->stego_fname,"wb");
    //Do error handling
    if(encinfo->stego_fptr==NULL)
    {
        fprintf(stderr,"ERROR: Unable to open file %s\n",encinfo->stego_fname);
        return e_failure;
    }

    return e_success;
}

Status check_capacity(EncodeInfo *encinfo)
{
    //storing the size of the image file
    uint size=get_image_bmp_size(encinfo->source_fptr,encinfo);
    encinfo->image_capacity=size;

    fseek(encinfo->secret_fptr,0,SEEK_END);

    //storing the size of the secret file data
    encinfo->secret_file_size=ftell(encinfo->secret_fptr);

    rewind(encinfo->secret_fptr);

    int size_info=strlen(MAGIC_STRING)+sizeof(int)+strlen(encinfo->extn_secret_file)+sizeof(int) + encinfo->secret_file_size;

    if(encinfo->image_capacity >= size_info*8)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status copy_bmp_header(FILE *source_fptr,FILE *stego_fptr)
{
    char arr[54];
    rewind(source_fptr);
    if(fread(&arr,54,1,source_fptr)!=1)
    {
        return e_failure;
    }

    if(fwrite(arr,54,1,stego_fptr)!=1)
    {
        return e_failure;
    }
    return e_success;
}

Status encode_byte_to_image(char *arr,char str)
{
    for(int i=0;i<8;i++)
    {
        arr[i]=(arr[i] & (~1))|((str>>i) & 1);
    }
    return e_success;
}

Status encode_string_to_image(char *str,int size,FILE *source_fptr,FILE *stego_fptr)
{
    char arr[8];//This array temporarily stores 8 image bytes
    for(int i=0;i<size;i++)
    {
        //Logic to encode single character
        if(fread(arr,8,1,source_fptr)!=1)
        {
            return e_failure;
        }
        encode_byte_to_image(arr,str[i]);
        if(fwrite(arr,8,1,stego_fptr)!=1)
        {
            return e_failure;
        }
    }
    return e_success;
}

Status encode_int_to_image(int size,FILE *source_fptr,FILE *stego_fptr)
{
    char arr[32];
    if(fread(arr,32,1,source_fptr)!=1)
    {
        return e_failure;
    }
    for(int i=0;i<32;i++)
    {
        arr[i]=(arr[i] & (~1)) | ((size>>i) & 1);
    }

    if(fwrite(arr,32,1,stego_fptr)!=1)
    {
        return e_failure;
    }
    return e_success;
}

Status encode_magic_string(char *magic_string,EncodeInfo *encinfo)
{
    return encode_string_to_image(magic_string,strlen(magic_string),encinfo->source_fptr,encinfo->stego_fptr);
    
}

Status encode_secret_file_ext_size(int size,EncodeInfo *encinfo)
{
    return encode_int_to_image(size,encinfo->source_fptr,encinfo->stego_fptr);
}

Status encode_secret_file_ext(char *str,EncodeInfo *encinfo)
{
    return encode_string_to_image(str,strlen(str),encinfo->source_fptr,encinfo->stego_fptr);
}
Status encode_secret_file_data_size(int size,EncodeInfo *encinfo)
{
    return encode_int_to_image(size,encinfo->source_fptr,encinfo->stego_fptr);
}

Status encode_secret_file_data(EncodeInfo *encinfo)
{
    char ch;
    char arr[8];

    while(fread(&ch,1,1,encinfo->secret_fptr)==1)
    {
        if(fread(arr,8,1,encinfo->source_fptr)!=1)
        {
            return e_failure;
        }
        encode_byte_to_image(arr,ch);
        if(fwrite(arr,8,1,encinfo->stego_fptr)!=1)
        {
            return e_failure;
        }
    }
    return e_success;
}

Status encode_remaining_image_data(FILE *source_fptr,FILE *stego_fptr)
{
    char ch;
    while(fread(&ch,1,1,source_fptr)==1)
    {
        if(fwrite(&ch,1,1,stego_fptr)!=1)
        {
            return e_failure;
        }
    }
    return e_success;
}
Status do_encoding(EncodeInfo *encinfo)
{
    if(Open_files(encinfo)==e_failure)
    {
        perror("Error: ");
        return e_failure;
    }

    // if(get_image_bmp_size(encinfo->source_fptr,encinfo)==e_failure)
    // {
    //     perror("Error: ");
    //     return e_failure;
    // }

    if(check_capacity(encinfo)==e_failure)
    {
        perror("Error: ");
        return e_failure;
    }

    if(copy_bmp_header(encinfo->source_fptr,encinfo->stego_fptr)==e_failure)
    {
        perror("Error: ");
        return e_failure;
    }

    if(encode_magic_string(MAGIC_STRING,encinfo)==e_failure)
    {
        perror("Error: ");
        return e_failure;
    }

    if(encode_secret_file_ext_size(strlen(encinfo->extn_secret_file),encinfo)==e_failure)
    {
        perror("Error: ");
        return e_failure;
    }

    if(encode_secret_file_ext(encinfo->extn_secret_file,encinfo)==e_failure)
    {
        perror("Error: ");
        return e_failure;
    }

    if(encode_secret_file_data_size(encinfo->secret_file_size,encinfo)==e_failure)
    {
        perror("Error: ");
        return e_failure;
    }

    if(encode_secret_file_data(encinfo)==e_failure)
    {
        perror("Error: ");
        return e_failure;
    }

    if(encode_remaining_image_data(encinfo->source_fptr,encinfo->stego_fptr)==e_failure)
    {
        perror("Error: ");
        return e_failure;
    }

    fclose(encinfo->source_fptr);
    fclose(encinfo->secret_fptr);
    fclose(encinfo->stego_fptr);
    return e_success;
}

