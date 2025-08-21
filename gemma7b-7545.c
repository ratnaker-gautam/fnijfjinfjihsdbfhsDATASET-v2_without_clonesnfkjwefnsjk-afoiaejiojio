//Gemma-7B DATASET v1.0 Category: Image Steganography ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1024

int main()
{
    char image[MAX_SIZE] = "image.jpg";
    char message[] = "Hello, world!";

    // Embed message into image
    steganography(image, message);

    // Extract message from image
    char extracted_message[MAX_SIZE] = "";
    steganography_extract(image, extracted_message);

    // Print extracted message
    printf("Extracted message: %s", extracted_message);

    return 0;
}

void steganography(char *image, char *message)
{
    // Calculate message length and allocate memory
    int message_length = strlen(message) + 1;
    char *buffer = malloc(message_length);

    // Copy message into buffer
    strcpy(buffer, message);

    // Open image file
    FILE *fp = fopen(image, "r");

    // Read image data
    unsigned char *image_data = (unsigned char *)malloc(MAX_SIZE);
    fread(image_data, 1, MAX_SIZE, fp);

    // Hide message in LSB of pixel values
    for (int i = 0; i < message_length; i++)
    {
        image_data[i] = image_data[i] & 0xFC | (buffer[i] & 0x3) << 2;
    }

    // Close image file and free memory
    fclose(fp);
    free(image_data);
    free(buffer);
}

void steganography_extract(char *image, char *extracted_message)
{
    // Open image file
    FILE *fp = fopen(image, "r");

    // Read image data
    unsigned char *image_data = (unsigned char *)malloc(MAX_SIZE);
    fread(image_data, 1, MAX_SIZE, fp);

    // Extract message from LSB of pixel values
    int message_length = 0;
    for (int i = 0; image_data[i] & 0xFC != 0; i++)
    {
        extracted_message[message_length++] = (image_data[i] & 0x3) >> 2;
    }

    // Close image file and free memory
    fclose(fp);
    free(image_data);
}