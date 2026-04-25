#include <stdio.h>
#include<string.h>
#include "decode.h"
#include "types.h"
#include"common.h"

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

/* Function to decode a single byte from 8 image bytes (LSB) */
char decode_byte_from_lsb(char *image_buffer)
{
    //collect the data from lsb side
    char ch = 0;
    for (int i = 0; i < 8; i++)
    {
        ch = (ch << 1) | (image_buffer[i] & 1);
    }
    return ch;
}

/*Function to Decode from encoded data*/
int decode_enc_from_lsb(char *buffer)
{
    //collect the data from lsb side
    int value = 0;
    for (int i = 0; i < 32; i++)
    {
        value = (value << 1) | (buffer[i] & 1);
    }
    return value;
}

/* Function to read and validate command line arguments */
Status read_and_validate_decode_args(int argc, char *argv[], DecodeInfo *decInfo)
{
    int len;

    // Step 1: Check if stego image filename has .bmp extension
    len = strlen(argv[2]);
    if (len > 4 && strcmp(argv[2] + (len - 4), ".bmp") == 0)
        decInfo->stego_image_fname = argv[2];
    else
    {
        printf("Error: Destination image must be .bmp\n");
        return e_failure;
    }

    // Step 2: If no output filename provided, use default "output"
    if (argc < 4)
    {
        decInfo->secret_fname = "output";
        return e_success;
    }

    // Step 3: Remove extension from argv[3] and store base name
    static char buffer[100];
    strcpy(buffer, argv[3]);
    char *base = strtok(buffer, ".");
    decInfo->secret_fname = base;

    printf("Read and validation successful\n");
    return e_success;
}

/* Function to open stego image file */
Status open_stego_files(DecodeInfo *decInfo)
{
    //step 1:open the file stego.bmp in read mode
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    //step 2:check the file its open or not
    if (decInfo->fptr_stego_image == NULL)
    {
        return e_failure;
    }
    //step 3: if everything passed and return successs
    printf("stego files opened successfully\n");
    return e_success;
}

/* Function to skip BMP header */
Status skip_bmp_header(FILE *fptr_image)
{
    // step 1:Move file pointer by 54 bytes (standard BMP header size)
    if (fseek(fptr_image, 54, SEEK_SET) != 0)
    {
        //its fseek != 0 its return failure
        return e_failure;
    }
    //step 2:its all passed correct print and return successs
    printf("54 bytes of bmp header skipped successfully\n");
    return e_success;
}

/* Function to decode and verify magic string */
Status decode_magic_string(DecodeInfo *decInfo)
{
    //step 1:create the buffer and magic string
     char buffer[8], magic[3];
     //step 2:run the loop until the magic string
    for (int i = 0; i < 2; i++)
    {
        //read the magic string from stego_image 
        fread(buffer, 1, 8, decInfo->fptr_stego_image);
        //store magic dtring in magic buffer
        magic[i] = decode_byte_from_lsb(buffer);  
    }
    magic[2] = '\0';
    //step 3:compare the magic string and orginal magic string
    if (strcmp(magic, MAGIC_STRING) == 0)
    //if it is matched and return success
    {
        printf("Magic string matched successfully\n");
        return e_success;
    }
    //if it is mismatched return failure
    else
    {
        printf("Magic string is mismatched\n");
        return e_failure;
    }
}

/* Function to decode secret file extension size */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    //step 1:create the buffer
    char buffer[32];
    //step 2:read the file extern of secret file size
    fread(buffer, 1, 32, decInfo->fptr_stego_image);
    decInfo->extn_size = decode_enc_from_lsb(buffer);
    //step 3: its read the file extension size print and return sucessfully
    printf("Decoded secret file extension size successfully\n");
    return e_success;
}

/* Function to decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo, char *file_extn, int extn_size)
{
    //step 1:create the buffer
    char buffer[8];
    //step 2:loop run the until file extn_size
    for (int i = 0; i < extn_size; i++)
    {
        //read the file extension
        fread(buffer, 1, 8, decInfo->fptr_stego_image);
        file_extn[i] = decode_byte_from_lsb(buffer);
    }
    //add NULL in the end file
    file_extn[extn_size] = '\0';
    // step 3: if everything is decoded,return e_success
    printf("Decoded secret file Extension successfully\n");
    return e_success;
}

/* Function to open output file*/
Status open_output_file(DecodeInfo *decInfo, char *file_extn)
{
    //step 1:create the string to store the secrete data
    char final_name[50];
   //step 2:it search . in the string
    if (strstr(decInfo->output_fname, ".") != NULL)
    {
        //copy the file name
        strcpy(final_name, decInfo->output_fname);
    }
    else
    {
       //copy the file name and concertetion
        strcpy(final_name, decInfo->output_fname);
        strcat(final_name, file_extn);
    }
    //step 3:open the  final_name file in write mode
    decInfo->fptr_output = fopen(final_name, "w");
    if (decInfo->fptr_output == NULL)
    {
        //check the file is open adderess point the null means return failure
        return e_failure;
    }
    //step 4:file save in final_name and return success
    printf("Decoded secret will be saved as: %s\n", final_name);
    return e_success;
}

/* Function to decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    //create the buffer
    char buffer[32];
    //read the secret file size
    fread(buffer, 1, 32, decInfo->fptr_stego_image);
    //store the buffer and call the function decode_int_from_lsb(buffer)
    decInfo->secret_file_size = decode_enc_from_lsb(buffer);
    printf("decoded secret size successfully\n");
    return e_success;
}

/* Function to decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    //step 1:create the buffer
    char buffer[8];
    //step 2:loop run until size
    for (int i = 0; i < decInfo->secret_file_size; i++)
    {
        //read the from stego_image to store buffer
        fread(buffer, 1, 8, decInfo->fptr_stego_image);
        //call the opertion to in function call
        char ch = decode_byte_from_lsb(buffer);
        //print the data in character by character
        fputc(ch, decInfo->fptr_output);
    }
    //step 3:close the file
    fclose(decInfo->fptr_output);
    printf("decoded secret file data successfully\n");
    return e_success;
}

/* Function to do decoding process*/
Status do_decoding(DecodeInfo *decInfo)
{
    // Step 1: Open stego image
    if (open_stego_files(decInfo) == e_failure)
    {
        printf("Error:Failed to open stego image\n");
        return e_failure;
    }

    // Step 2: Skip BMP header
    if (skip_bmp_header(decInfo->fptr_stego_image) == e_failure)
    {
        printf("Error:Failed to skip BMP header\n");
        return e_failure;
    }

    // Step 3: Decode magic string
    if (decode_magic_string(decInfo) == e_failure)
    {
        printf("Error:Failed to decode magic string\n");
        return e_failure;
    }

    // Step 4: Decode secret file extension size
    if (decode_secret_file_extn_size(decInfo) == e_failure)
    {
        printf("Error:Failed to decode secret file extension size.\n");
        return e_failure;
    }

    // Step 5: Decode secret file extension
    char file_extn[10];
    if (decode_secret_file_extn(decInfo, file_extn, decInfo->extn_size) == e_failure)
    {
        printf("Error:Failed to decode secret file extension.\n");
        return e_failure;
    }

    // Step 6: Prepare output file name
    strcpy(decInfo->output_fname, decInfo->secret_fname);

    // Step 7: Open output file
    if (open_output_file(decInfo, file_extn) == e_failure)
    {
        printf("Error:Failed to create output file.\n");
        return e_failure;
    }

    // Step 8: Decode secret file size
    if (decode_secret_file_size(decInfo) == e_failure)
    {
        printf("Error:Failed to decode secret file size.\n");
        return e_failure;
    }

    // Step 9: Decode secret file data
    if (decode_secret_file_data(decInfo) == e_failure)
    {
        printf("Failed to decode secret file data.\n");
        return e_failure;
    }

    // Step 10: Close stego image file
    fclose(decInfo->fptr_stego_image);

    // If everything is done return e_success
    return e_success;
}

