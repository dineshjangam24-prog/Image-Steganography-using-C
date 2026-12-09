HOW TO RUN THE File
First, open the terminal in your project folder and compile all the C files using gcc *.c.
If compilation is successful, an executable file named a.out will be created.


MAIN PROCESS

Make sure your files such as main.c, encode.c, decode.c, encode.h, decode.h, types.h, and common.h are in the same folder.

For encoding, keep your BMP image and secret file in the same folder and run ./a.out -e beautiful.bmp secret.txt. Here, -e means encoding, beautiful.bmp is the source image, and secret.txt is the file you want to hide. The program will create the stego image, such as stego.bmp.

For decoding, run ./a.out -d stego.bmp output. Here, -d means decoding, stego.bmp is the image containing the hidden data, and output is the base name for the recovered file. Since the original extension was stored during encoding, the program automatically creates output.txt. You can then check the recovered content using cat output.txt.
The main.c file is the entry point of the Steganography project. 
It accepts command-line arguments from the user and determines whether the user wants to perform encoding or decoding using the check_operation_type() function.
If the operation is -e, an EncodeInfo structure is created, the encoding arguments are validated using read_and_validate_encode_args(), and then do_encoding() is called to hide the secret file inside the source BMP image.
If the operation is -d, a DecodeInfo structure is created, the decoding arguments are validated using read_and_validate_decode_args(), and do_decoding() is called to extract the secret file from the stego image. 
The main.c file also checks for insufficient or invalid arguments and displays appropriate success or error messages.
 
                    main()
                       |
                       ↓
                 argc < 2 ?
                  /       \
                YES        NO
                 |          |
              ERROR         ↓
                         argv[1]
                            |
                            ↓
                 check_operation_type()
                     /          \
                  -e             -d
                   |              |
                   ↓              ↓
              EncodeInfo      DecodeInfo
                   |              |
                   ↓              ↓
          Validate arguments  Validate arguments
                   |              |
                   ↓              ↓
              do_encoding()   do_decoding()
                   |              |
              /         \      /       \
           success    failure success  failure
              |           |      |        |
              ↓           ↓      ↓        ↓
           Success      Error  Success   Error

Encode process

The encode.c file is responsible for performing the complete encoding process in the Steganography project. First, it reads and validates the command-line arguments, including the source BMP image, secret file, and optional output file.
 It then opens the required files and calculates the image capacity and secret file size. The capacity is checked to make sure the source image has enough space to store all the required secret information.

After checking the capacity, the BMP header is copied from the source image to the stego image. 
The encoding process then starts by storing the magic string *# in the LSBs of the image bytes. Next, the secret file extension size, secret file extension such as .txt, and secret file size are encoded into the image.
 Integer values are stored using 32 image bytes, while each character is stored using 8 image bytes by modifying their least significant bits.

Finally, the complete secret file data is read character by character and encoded into the LSBs of the image.
 After all the secret data has been encoded, the remaining image data is copied from the source image to the stego image without modification. The files are then closed, and the final stego image is generated successfully.
             ┌─────────────┐
             │    START    │
             └──────┬──────┘
                    ↓
       ┌────────────────────────┐
       │ Validate Encode Args    │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Open Source & Secret   │
       │ Files                  │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Check Image Capacity   │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Copy BMP Header        │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Encode Magic String    │
       │        (*#)            │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Encode Extension Size  │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Encode File Extension  │
       │        (.txt)          │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Encode Secret File Size│
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Encode Secret Data     │
       │       (LSB)            │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Copy Remaining Image   │
       │ Data                   │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Close Files & Create   │
       │ Stego Image            │
       └───────────┬────────────┘
                   ↓
             ┌─────────────┐
             │     END     │
             └─────────────┘

Decode process
The decoding process starts by validating the arguments and opening the stego image. 
The BMP header is skipped, and the magic string *# is decoded from the LSBs to verify that the image contains hidden data. Then the decoder extracts the secret file extension size and the file extension such as .txt.

Next, the decoder extracts the secret file size and creates the output file using the decoded extension, for example output.txt.
 It then decodes the secret data byte by byte from the LSBs and writes it into the output file. Finally, all files are closed and the original secret file is recovered.
             ┌─────────────┐
             │    START    │
             └──────┬──────┘
                    ↓
       ┌────────────────────────┐
       │ Validate Decode Args   │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Open Stego Image       │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Skip BMP Header        │
       │       (54 bytes)       │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Decode Magic String    │
       │        (*#)            │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Decode Extension Size  │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Decode File Extension  │
       │        (.txt)          │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Create Output File     │
       │     output.txt         │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Decode Secret File     │
       │        Size            │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Decode Secret Data     │
       │        (LSB)           │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Write Data to Output   │
       │        File            │
       └───────────┬────────────┘
                   ↓
       ┌────────────────────────┐
       │ Close Files            │
       └───────────┬────────────┘
                   ↓
             ┌─────────────┐
             │     END     │
             └─────────────┘