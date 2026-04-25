#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h" // Contains user defined types

/*
 * Structure to store information required for
 * decoding secret file from source Image
 * Info about output and intermediate data is
 * also stored
 */

typedef struct _DecodeInfo
{
    char *stego_image_fname;   // Stego image file name
    FILE *fptr_stego_image;    // File pointer for stego image

    char *secret_fname;        // Secret file base name
    char output_fname[50];     // Final output file name
    FILE *fptr_output;         // File pointer for output file

    int extn_size;             // Size of file extension
    char extn_secret_file[10]; // Secret file extension

    int secret_file_size;      // Size of secret file
    
} DecodeInfo;                  // Structure alias


/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(int argc,char *argv[], DecodeInfo *decInfo);

/* Perform the encoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p files */
Status open_stego_files(DecodeInfo *decInfo);

/* Get File pointers for o/p files */
Status open_output_file(DecodeInfo *decInfo, char *file_extn);

/* skip the header file*/
Status skip_bmp_header(FILE *fptr_image);

/* decode magic string*/
Status decode_magic_string(DecodeInfo *decInfo);

/* decode extension size*/
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* decode extension */
Status decode_secret_file_extn(DecodeInfo *decInfo, char *file_extn, int extn_size);

/* decode secret file size*/
Status decode_secret_file_size(DecodeInfo *decInfo);

/* decode secret file data*/
Status decode_secret_file_data(DecodeInfo *decInfo);

/* decode byte from lsb*/
char decode_byte_from_lsb(char *buffer);

/* Extract all data from encoding*/
int decode_enc_from_lsb(char *buffer);

#endif