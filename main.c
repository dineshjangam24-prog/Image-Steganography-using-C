/*
Name            : J.Dinesh
Batch ID        : 26018B_280
Project Title   : Steaganography (LSB Image Steaganography)
Documentation:
            This is used where we want to Hide Msg.Here we are hidding the data inside the image.The Operation is done in Two parts. They are Encoding and Decoding.
    Encoding: In Encoding we are hidding data in a sequence in the LSBs of image data. Firstly before hidding data ,we copy header of "54 bytes" of beautiful.bmp which contains image related information and it is placed in stegoimage.bmp.The magic string length(4 bytes) is placed in image in the next 32 bytes of LSBS.
        The  magic string string is encoded in the stego image.bmp which is taken from the src_image.Next Extension size of sec file is encoded in stegoimage.bmp.Extension of sec file is encoded and then size of secret data.Now The Secret data is encoded character by character inside the stego image.Then the remaining data to the stegoimage.bmp from beautiful.bmp
    Decoding:
            In Decoding We getting the text that we are encoded.
        We read the magic str from user. After 54 bytes the magic string length of 32 bytes is decoded.we get integer value. with that val we decod the next bytes like decoded_val*8 for getting of magic string.Here we compare both strings .If strings matches further operation continues..
        The size of extension is decoded in the next 32 bytes.With that size the size *8 bytes are decoded.We get extension like .html or .txt.Then the secret size is also decoded in the 32 bytes.and then val we get we read the next bytes of sec_data_size*8 bytes in stegoimage.bmp.At the same we write the data in to the output file.
        Here we get the Decoded MSG.

            */




#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"
#include "common.h"


OperationType check_operation_type(char *symbol);


int main(int argc, char *argv[])
{
    /* Check minimum arguments */

    if(argc < 2)
    {
        printf("ERROR: Invalid arguments\n");
        return 1;
    }


    /* ================= ENCODE ================= */

    if(check_operation_type(argv[1]) == e_encode)
    {
        EncodeInfo encInfo;


        /* Minimum:
         * ./a.out -e source.bmp secret.txt
         */

        if(argc < 4)
        {
            printf("ERROR: Insufficient arguments for encoding\n");
            return 1;
        }


        if(read_and_validate_encode_args(
                argv,
                &encInfo) == e_success)
        {
            if(do_encoding(&encInfo)
               == e_success)
            {
                printf("Encoding successful\n");
            }
            else
            {
                printf("ERROR: Unable to encode\n");
                return 1;
            }
        }
        else
        {
            printf("ERROR: Invalid arguments\n");
            return 1;
        }
    }


    /* ================= DECODE ================= */

    else if(check_operation_type(argv[1]) == e_decode)
    {
        DecodeInfo decInfo;


        /* Minimum:
         * ./a.out -d stego.bmp
         */

        if(argc < 3)
        {
            printf("ERROR: Insufficient arguments for decoding\n");
            return 1;
        }


        if(read_and_validate_decode_args(
                argv,
                &decInfo) == e_success)
        {
            if(do_decoding(&decInfo)
               == e_success)
            {
                printf("Decoding successful\n");
            }
            else
            {
                printf("ERROR: Unable to decode\n");
                return 1;
            }
        }
        else
        {
            printf("ERROR: Invalid arguments\n");
            return 1;
        }
    }


    /* ================= UNSUPPORTED ================= */

    else
    {
        printf("ERROR: Unsupported operation\n");
        return 1;
    }


    return 0;
}


/* Check operation type */

OperationType check_operation_type(char *symbol)
{
    if(strcmp(symbol, "-e") == 0)
    {
        return e_encode;
    }

    else if(strcmp(symbol, "-d") == 0)
    {
        return e_decode;
    }

    return e_unsupported;
}