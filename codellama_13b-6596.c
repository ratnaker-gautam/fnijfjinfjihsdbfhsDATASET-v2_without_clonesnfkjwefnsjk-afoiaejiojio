//Code Llama-13B DATASET v1.0 Category: Image Steganography ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGE_SIZE 1024
#define MAX_MESSAGE_SIZE 256

void encode_image(char *image_file, char *message, char *output_file) {
    FILE *image_fp, *output_fp;
    int i, j, k;
    unsigned char pixel[3], data[MAX_MESSAGE_SIZE];
    char *msg_ptr;

    // Open image file for reading and output file for writing
    image_fp = fopen(image_file, "rb");
    output_fp = fopen(output_file, "wb");

    // Read image data and convert to grayscale
    for (i = 0; i < MAX_IMAGE_SIZE; i++) {
        fread(pixel, 3, 1, image_fp);
        pixel[0] = (pixel[0] + pixel[1] + pixel[2]) / 3;
        fwrite(pixel, 1, 1, output_fp);
    }

    // Read message and convert to binary data
    msg_ptr = message;
    for (i = 0; i < MAX_MESSAGE_SIZE; i++) {
        data[i] = *msg_ptr++;
    }

    // Embed message in image data
    for (i = 0; i < MAX_IMAGE_SIZE; i++) {
        fread(pixel, 1, 1, output_fp);
        for (j = 0; j < 8; j++) {
            if (i * 8 + j < MAX_MESSAGE_SIZE) {
                pixel[0] |= (data[i * 8 + j] & 1) << j;
            }
        }
        fwrite(pixel, 1, 1, output_fp);
    }

    // Close files
    fclose(image_fp);
    fclose(output_fp);
}

void decode_image(char *image_file, char *message) {
    FILE *image_fp;
    int i, j, k, msg_size;
    unsigned char pixel[3], data[MAX_MESSAGE_SIZE];
    char *msg_ptr;

    // Open image file for reading
    image_fp = fopen(image_file, "rb");

    // Read image data and convert to grayscale
    for (i = 0; i < MAX_IMAGE_SIZE; i++) {
        fread(pixel, 3, 1, image_fp);
        pixel[0] = (pixel[0] + pixel[1] + pixel[2]) / 3;
    }

    // Extract message from image data
    msg_size = 0;
    msg_ptr = message;
    for (i = 0; i < MAX_IMAGE_SIZE; i++) {
        fread(pixel, 1, 1, image_fp);
        for (j = 0; j < 8; j++) {
            if (i * 8 + j < MAX_MESSAGE_SIZE) {
                data[i * 8 + j] = (pixel[0] >> j) & 1;
            }
        }
    }

    // Convert binary data to ASCII message
    for (i = 0; i < MAX_MESSAGE_SIZE; i++) {
        *msg_ptr++ = data[i];
    }

    // Close file
    fclose(image_fp);
}

int main() {
    char image_file[] = "image.bmp";
    char output_file[] = "output.bmp";
    char message[] = "This is a secret message.";
    char decoded_message[MAX_MESSAGE_SIZE];

    encode_image(image_file, message, output_file);
    decode_image(output_file, decoded_message);

    printf("Encoded message: %s\n", message);
    printf("Decoded message: %s\n", decoded_message);

    return 0;
}