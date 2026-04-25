/*
    Name : Srileka R
    Date : 03.09.2025
    Description : This project implements image steganography using LSB technique for encoding and decoding data 
*/

#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

//OperationType check_operation_type() -function prototype
OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
 
    // Step 1 : Check the argc >= 4 true - > step 2
    if(argc >= 4)
    {
       // Step 2 : Call the check_operation_type(argv[1]) == e_encode )) true - > step 3
       OperationType op_type = check_operation_type(argv[1]);
       if(op_type == e_encode )
       {
          // Step 3 : Declare structure variable EncodeInfo enc_info
           EncodeInfo enc_info;
          // Step 4 : Call the read_and_validate_encode_args(argv,&enc_info)== e_success)
          if(read_and_validate_encode_args(argv,&enc_info)== e_success)
          {
             // true -> Step 5 , false - > terminate the program
             // Step 5 : Call the do_encoding (&encInfo);
             if(do_encoding (&enc_info) == e_success)
             printf("Encoding Completed successfully\n");
             else
             {
               printf("Encoding failed\n");
               return e_failure;
             }
          }
          else
          {
           printf("Read and validate encoding failed\n");
           return e_failure;
          }
       } 
       
       // Step 2 : Call the check_operation_type(argv[1]) == e_decode )) true - > step 3
       else if(op_type == e_decode )
       {
          // Step 3 : Declare structure variable DecodeInfo enc_info
           DecodeInfo dec_info;
          // Step 4 : Call the read_and_validate_encode_args(argv,&enc_info)== e_success)
          if(read_and_validate_decode_args(argc,argv,&dec_info)== e_success)
          {
             //  true -> Step 5 , false - > terminate the program
             // Step 5 : Call the do_encoding (&decInfo);
             if(do_decoding (&dec_info) == e_success)
             printf("Decoding Completed successfully\n");
             else
             {
               printf("Decoding failed\n");
               return e_failure;
             }
          }
          else
          {
           printf("Read and validate decoding failed\n");
           return e_failure;
          }
       } 
    }
    // if it is invalid give prompt how to use
    else
    {
      printf("Invalid input it should be either encoding or decoding\n");
      printf("USAGE for encoding: ./a.out -e <.bmp file> <secret.txt> [output.bmp]\n");
      printf("USAGE for decoding: ./a.out -d <.bmp file> [output file]\n");
      return e_unsupported;
    }
   
}

OperationType check_operation_type(char *symbol)
{
    // Step 1 : Check whether the symbol is -e or not true - > return e_encode false -> Step 2
    if(strcmp(symbol, "-e") == 0)
     return e_encode;
    // Step 2 : Check whether the symbol is -d or not true - > return e_decode 
    else if(strcmp(symbol, "-d") == 0)
     return e_decode;
    
    //false -> return e_unsupported
    else 
    {
     printf("This character is not valid\n");
     return e_unsupported;
    }
}