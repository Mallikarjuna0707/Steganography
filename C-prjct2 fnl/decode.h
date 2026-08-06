#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"
#include "common.h"

/* Macros */
#define MAX_FILE_SUFFIX 20
#define MAGIC_STRING_SIZE 2

/*
 * Structure to store information required for
 * decoding secret file from stego image
 */

typedef struct _DecodeInfo
{
    /* Stego Image Info */
    char *stego_fname;
    FILE *stego_fptr;

    /* Output Secret File Info */
    char *output_fname;
    FILE *output_fptr;

    /* Secret File Info */
    char extn_secret_file[MAX_FILE_SUFFIX];
    long secret_file_size;

} DecodeInfo;

/* Decoding function prototypes */

/* Validate decode arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Open stego image file */
Status open_decode_files(DecodeInfo *decInfo);

/* Verify magic string from image */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode secret file extension size */
Status decode_secret_file_ext_size(int *size, DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_ext(char *extn, int size, DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(long *size, DecodeInfo *decInfo);

/* Decode actual secret file content */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Perform complete decoding process */
Status do_decoding(DecodeInfo *decInfo);

#endif