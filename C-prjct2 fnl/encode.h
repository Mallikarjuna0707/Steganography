#include<stdio.h>
#ifndef ENCODE_H
#define ENCODE_H

#include "types.h" /*Contains User defined types*/
#include "common.h"  

/*Macros */
#define SECRET_BUF_SIZE 1
#define IMAGE_BUF_SIZE (SECRET_BUF_SIZE * 8)
#define EXT_SIZE 20

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

typedef struct _EncodeInfo
{
    /* Source Image info */
    char *source_fname;
    FILE *source_fptr;
    uint image_capacity;/*To store total size of the image*/
    uint bits_per_pixel;/*To store bytes per pixel */

    /* Secret File Info */
    char *secret_fname;
    FILE *secret_fptr;
    char extn_secret_file[EXT_SIZE];
    long secret_file_size;

    /* Stego Image Info */
    char *stego_fname;
    FILE *stego_fptr;
}EncodeInfo;

/* Encoding function prototype */

OperationType check_operation_type(char *argv[]);

/* Validate command-line arguments */
Status read_and_validate_argvs(char *argv[],EncodeInfo *encinfo);

/*To get overall source image size*/
uint get_image_bmp_size(FILE *source_fptr,EncodeInfo *encinfo);

/* Open source, secret and stego files */
Status Open_files(EncodeInfo *encinfo);

/* Check whether image has enough capacity to store secret data */
Status check_capacity(EncodeInfo *encinfo);

/* Copy 54-byte BMP header unchanged */
Status copy_bmp_header(FILE *source_fname,FILE *stego_fname);

/* Encode magic string for identification */
Status encode_magic_string(char *magic_string,EncodeInfo *encinfo);

/* Encode secret file extension size */
Status encode_secret_file_ext_size(int size,EncodeInfo *encinfo);

/* Encode secret file extension */
Status encode_secret_file_ext(char *str,EncodeInfo *encinfo);

/* Encode secret file size */
Status encode_secret_file_data_size(int size,EncodeInfo *encinfo);

/* Encode actual secret file content */
Status encode_secret_file_data(EncodeInfo *encinfo);

/* Copy remaining image bytes after encoding */
Status encode_remaining_image_data(FILE *source_fptr,FILE *stego_fptr);

/* Perform complete encoding process */
Status do_encoding(EncodeInfo *encinfo);

#endif

