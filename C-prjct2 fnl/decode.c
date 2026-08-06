#include <stdio.h>
#include <string.h>
#include "types.h"
#include "decode.h"
#include "common.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    /* Validate stego image */
    char *ext = strrchr(argv[2], '.');

    if (ext && strcmp(ext, ".bmp") == 0)
    {
        decInfo->stego_fname = argv[2];
    }
    else
    {
        printf("Only BMP files are supported\n");
        return e_failure;
    }

    /* Output file name */

    if (argv[3] != NULL)
    {
        decInfo->output_fname = argv[3];
    }
    else
    {
        decInfo->output_fname = "output";
    }

    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->stego_fptr = fopen(decInfo->stego_fname, "rb");

    if (decInfo->stego_fptr == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open %s\n",decInfo->stego_fname);
        return e_failure;
    }

    return e_success;
}

Status decode_byte_from_image(char *buffer, char *data)
{
    *data = 0;

    for (int i = 0; i < 8; i++)
    {
        *data |= ((buffer[i] & 1) << i);
    }

    return e_success;
}

Status decode_string_from_image(char *str, int size, FILE *stego_fptr)
{
    char buffer[8];

    for (int i = 0; i < size; i++)
    {
        if (fread(buffer, 8, 1, stego_fptr) != 1)
        {
            return e_failure;
        }

        decode_byte_from_image(buffer, &str[i]);
    }

    str[size] = '\0';

    return e_success;
}

Status decode_int_from_image(int *num, FILE *stego_fptr)
{
    char buffer[32];

    *num = 0;

    if (fread(buffer, 32, 1, stego_fptr) != 1)
    {
        return e_failure;
    }

    for (int i = 0; i < 32; i++)
    {
        *num |= ((buffer[i] & 1) << i);
    }

    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic[strlen(MAGIC_STRING) + 1];

    /* Skip BMP header */
    fseek(decInfo->stego_fptr, 54, SEEK_SET);

    if (decode_string_from_image(magic, strlen(MAGIC_STRING), decInfo->stego_fptr) == e_failure)
    {
        return e_failure;
    }

    if (strcmp(magic, MAGIC_STRING) == 0)
    {
        return e_success;
    }

    return e_failure;
}

Status decode_secret_file_ext_size(int *size, DecodeInfo *decInfo)
{
    return decode_int_from_image(size, decInfo->stego_fptr);
}

Status decode_secret_file_ext(char *extn, int size, DecodeInfo *decInfo)
{
    if (decode_string_from_image(extn, size, decInfo->stego_fptr) == e_failure)
    {
        return e_failure;
    }

    extn[size] = '\0';

    return e_success;
}

Status decode_secret_file_size(long *size, DecodeInfo *decInfo)
{
    int temp;

    if (decode_int_from_image(&temp,decInfo->stego_fptr) == e_failure)
    {
        return e_failure;
    }

    *size = temp;

    return e_success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;

    for (long i = 0; i < decInfo->secret_file_size; i++)
    {
        if (fread(buffer, 8, 1, decInfo->stego_fptr) != 1)
        {
            return e_failure;
        }

        decode_byte_from_image(buffer, &ch);

        if (fwrite(&ch, 1, 1, decInfo->output_fptr) != 1)
        {
            return e_failure;
        }
    }

    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    int ext_size;
    char output_file[50];

    /* Open stego image */

    if (open_decode_files(decInfo) == e_failure)
    {
        return e_failure;
    }

    /* Decode magic string */
    if (decode_magic_string(decInfo) == e_failure)
    {
        printf("Magic string not found\n");
        return e_failure;
    }

    /* Decode extension size */
    if (decode_secret_file_ext_size(&ext_size, decInfo) == e_failure)
    {
        return e_failure;
    }

    /* Decode extension */
    if (decode_secret_file_ext(decInfo->extn_secret_file,ext_size,decInfo) == e_failure)
    {
        return e_failure;
    }

    /* Create output file name */

    strcpy(output_file, decInfo->output_fname);
    strcat(output_file, decInfo->extn_secret_file);

    decInfo->output_fptr = fopen(output_file, "wb");

    if (decInfo->output_fptr == NULL)
    {
        perror("fopen");
        return e_failure;
    }

    /* Decode secret file size */
    if (decode_secret_file_size(&decInfo->secret_file_size, decInfo) == e_failure)
    {
        return e_failure;
    }

    /* Decode secret file data */
    if (decode_secret_file_data(decInfo) == e_failure)
    {
        return e_failure;
    }

    fclose(decInfo->stego_fptr);
    fclose(decInfo->output_fptr);

    return e_success;
}