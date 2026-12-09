#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "common.h"
/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);

    uint size = ftell(fptr);

    rewind(fptr);

    return size;
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    // step 1 -> check argv[2] is having .bmp or not
        //yes -> store the file name into encInfo -> src_image_fname = argv[2]
        //no - > return e_failure
    if(strstr(argv[2], ".bmp") == NULL){
        printf("ERROR: Invalid arguments\n");
        return e_failure;
    }
    encInfo->src_image_fname = argv[2];
    

    // step 2 -> check argv[3] is having extn there or not
        // yes - > store the file name into encInfo -> secret_fname = argv[3]
        // no -> return e_failure
        //also count the extension  by extn_secret_file
    if(strstr(argv[3], ".") == NULL){
        printf("ERROR: Invalid arguments\n");
        return e_failure;
    }
    encInfo->secret_fname = argv[3];
    strcpy(encInfo->extn_secret_file, strstr(argv[3], "."));

    
    // step 3 -> check argv[4] is NULL or not
        //yes -> check argv[4] is having .bmp or not
                //yes -> store the file name into encInfo -> stego_image_fname = argv[4]
                //no - > return e_failure
        
        //no -> store default name the encInfo -> stego_image_fname = "stego.bmp"

    if(argv[4] != NULL){
        if(strstr(argv[4], ".bmp") == NULL){
        printf("ERROR: Invalid arguments\n");
        return e_failure;
        }
        encInfo->stego_image_fname = argv[4];
    }
    else{
        encInfo->stego_image_fname = "stego.bmp";
    }
    return e_success;
     
    // return e_success;
}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
     //step 1 -> encInfo -> image_capacity = call get_image_size_for_bmp(encoInfo -> fptr_src_image)

    //step 2 -> encInfo -> size_secret_file = call get_file_size(encInfo -> fptr_secret)

    //step 3 -> check encInfo -> image_capacity > 16 + 32 + (strlen(encInfo -> extn_secret_file) * 8) + 32 + (encInfo -> size_secret_file * 8)
                //t -> return e_success;
                //f -> return e_failure
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    if(encInfo->image_capacity >=
   16 + 32 +
   (strlen(encInfo->extn_secret_file) * 8) +
   32 +
   (encInfo->size_secret_file * 8))
{
    return e_success;
}

return e_failure;

}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    //step 1 -> rewind source image file
    //step 2 -> read 54 bytes from source image file by usng fread
    //step 3 -> write 54 bytes to destination image file by usng fwrite
    char buffer[54];
    rewind(fptr_src_image);
    fread(buffer,sizeof(char),54,fptr_src_image);
    fwrite(buffer,sizeof(char),54,fptr_dest_image);
    return e_success;

}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    //char buffer[8];
    char buffer[8];

    for(int i = 0; i < strlen(magic_string); i++){
        fread(buffer, sizeof(char),8, encInfo->fptr_src_image);
        encode_byte_to_lsb(magic_string[i], buffer);
        fwrite(buffer,sizeof(char),8, encInfo->fptr_stego_image);

          //step 1 -> read 8 bytes from source image file by usng fread
          
    
    //step 2 -> encode_byte_to_lsb(magic_string[i], buffer)

    //step 3 -> write 8 bytes to destination image file by usng fwrite
    }

  



    return e_success;

}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buffer[32];
        fread(buffer, sizeof(char),32, encInfo->fptr_src_image);
        encode_size_to_lsb(size, buffer);
        fwrite(buffer,sizeof(char),32, encInfo->fptr_stego_image);

    return e_success;
    //step 1 -> read 32 bytes from source image file by usng fread
    //step 2 -> encode_size_to_lsb(size, buffer)
    //step 3 -> write 32 bytes to destination image file by usng fwrite

    //step 4 -> return e_success

}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buffer[8];
    for(int i = 0; i < strlen(file_extn); i++){
        fread(buffer, sizeof(char),8, encInfo->fptr_src_image);
        encode_byte_to_lsb(file_extn[i], buffer);
        fwrite(buffer,sizeof(char),8, encInfo->fptr_stego_image);
    }
    return e_success;

    //step 1 -> read 8 bytes from source image file by usng fread
    //step 2 -> encode_byte_to_lsb(file_extn[i], buffer)
    //step 3 -> write 8 bytes to destination image file by usng fwrite
    //repeat this three steps for strlen(file_extn) times
    //step 4 -> return e_success
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];
        fread(buffer, sizeof(char),32, encInfo->fptr_src_image);
    encode_size_to_lsb(file_size, buffer);
    fwrite(buffer,sizeof(char),32, encInfo->fptr_stego_image);

     return e_success;
    
    //step 1 -> read 32 bytes from source image file by usng fread
    //step 2 -> encode_size_to_lsb(file_size, buffer)
    //step 3 -> write 32 bytes to destination image file by usng fwrite
    //repeat this three steps for file_size times
    //step 4 -> return e_success


}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    char buffer[8];
 // step 1 -> read data from secret file and store into encInfo -> secret_data
    //char buffer[8];

    //step 2 -> read 8 bytes from source image file by usng fread
    //step 3 -> encode_byte_to_lsb(encInfo -> secret_data[i], buffer)
    //step 4 -> write 8 bytes to destination image file by usng fwrite
    //repeat this three steps for strlen(encInfo -> size_secret_file) times
    //step 5 -> return e_success
    
    for(long i = 0; i < encInfo->size_secret_file; i++)
    {
        fread(&ch, sizeof(char), 1, encInfo->fptr_secret);

        fread(buffer, sizeof(char), 8, encInfo->fptr_src_image);

        encode_byte_to_lsb(ch, buffer);

        fwrite(buffer, sizeof(char), 8, encInfo->fptr_stego_image);
    }

    return e_success;
}

   

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer[8];
    size_t bytes_read;

    while((bytes_read = fread(buffer, sizeof(char), 8, fptr_src)) > 0)
    {
        fwrite(buffer, sizeof(char), bytes_read, fptr_dest);
    }

    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    //write logic to encode the char
    for(int i = 0; i < 8; i++){
        int bit=(data>>(7-i))&1;
        image_buffer[i] = (image_buffer[i] & 254) | bit;

    }
    return e_success;
}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    for(int i = 0; i < 32; i++)
    {
        int bit = (size >> (31-i)) & 1;

        imageBuffer[i] = (imageBuffer[i] & 254) | bit;
    }

    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    //step 1 -> check open_files(encInfo) is returning e_success or not
            //no -> print error return e_failure
            //yes -> print success and goto next step

    //step 2 -> check check_capacity(encInfo) is returning e_success or not
            //no -> print error return e_failure
            //yes -> print success and goto next step
    if(open_files(encInfo) == e_success){
        if(check_capacity(encInfo) == e_success){
            printf("Success\n");
        }
        else{
            printf("ERROR: Insufficient capacity\n");
            return e_failure;
        }
    }
    else{
        printf("ERROR: Unable to open files\n");
        return e_failure;
    }


    //step 3 -> call copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image)
        //yes -> print success and goto next step
        //no -> print error return e_failure

        if(copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success){
            printf("Success\n");
        }
        else{
            printf("ERROR: Unable to copy bmp header\n");
            return e_failure;
        }

    //step 4 -> call encode_magic_string(MAGIC_STRING, encInfo)
        //yes -> print success and goto next step
        //no -> print error return e_failure
    if(encode_magic_string(MAGIC_STRING, encInfo) == e_success){
        printf("Success\n");
    }
    else{
        printf("ERROR: Unable to encode magic string\n");
        return e_failure;
    }

    //step 5 -> call encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo);
        //yes -> print success and goto next step
        //no -> print error return e_failure

    if(encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo) == e_success){
        printf("Success\n");
    }
    else{
        printf("ERROR: Unable to encode secret file extension\n");
        return e_failure;
    }
    //step 6-> call encode_secret_file_extn(strlen(encInfo -> extn_secret_file), encInfo); 
        //yes -> print success and goto next step
        //no -> print error return e_failure

    if(encode_secret_file_extn(encInfo -> extn_secret_file, encInfo) == e_success){
        printf("Success\n");
    }
    else{
        printf("ERROR: Unable to encode secret file extension\n");
        return e_failure;
    }
    // step 7 -> call encode_secret_file_size(encInfo -> size_secret_file, encInfo);
    //     //yes -> print success and goto next step
    //     //no -> print error return e_failure
    if(encode_secret_file_size(encInfo -> size_secret_file, encInfo) == e_success){
        printf("Success\n");
    }
    else{
        printf("ERROR: Unable to encode secret file size\n");
        return e_failure;
    }
    // step 8 -> call encode_secret_file_data(encInfo-> fptr_secret, encInfo);
    //     //yes -> print success and goto next step
    //     //no -> print error return e_failure

    if(encode_secret_file_data(encInfo) == e_success){
        printf("Success\n");
    }
    else{
        printf("ERROR: Unable to encode secret file data\n");
        return e_failure;
    }
    // step 9 -> call copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image)
    //     //yes -> print success and goto next step
    //     //no -> print error return e_failure

    if(copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_success){
        printf("Success\n");
    }
    else{
        printf("ERROR: Unable to copy remaining image data\n");
        return e_failure;
    }
    return e_success;

    //step 10 -> return e_success
   
}