//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Define the maximum size of the image
#define MAX_SIZE 1024 * 1024

// Define the maximum size of the message
#define MAX_MESSAGE_SIZE 1024

// Define the number of bits per pixel
#define BITS_PER_PIXEL 8

// Define the number of channels per pixel
#define CHANNELS_PER_PIXEL 3

// Define the magic number for the image
#define MAGIC_NUMBER 0x424D

// Define the structure of the image
typedef struct {
    uint32_t magic_number;
    uint32_t file_size;
    uint32_t reserved1;
    uint32_t reserved2;
    uint32_t offset;
    uint32_t header_size;
    uint32_t width;
    uint32_t height;
    uint16_t planes;
    uint16_t bit_count;
    uint32_t compression;
    uint32_t size_of_image;
    uint32_t x_resolution;
    uint32_t y_resolution;
    uint32_t number_of_colors;
    uint32_t important_colors;
    uint8_t data[MAX_SIZE];
} image_t;

// Define the structure of the message
typedef struct {
    uint32_t size;
    char data[MAX_MESSAGE_SIZE];
} message_t;

// Function to read the image from a file
int read_image(const char *filename, image_t *image)
{
    // Open the file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return 1;
    }

    // Read the header
    fread(&image->magic_number, sizeof(uint32_t), 1, fp);
    fread(&image->file_size, sizeof(uint32_t), 1, fp);
    fread(&image->reserved1, sizeof(uint32_t), 1, fp);
    fread(&image->reserved2, sizeof(uint32_t), 1, fp);
    fread(&image->offset, sizeof(uint32_t), 1, fp);
    fread(&image->header_size, sizeof(uint32_t), 1, fp);
    fread(&image->width, sizeof(uint32_t), 1, fp);
    fread(&image->height, sizeof(uint32_t), 1, fp);
    fread(&image->planes, sizeof(uint16_t), 1, fp);
    fread(&image->bit_count, sizeof(uint16_t), 1, fp);
    fread(&image->compression, sizeof(uint32_t), 1, fp);
    fread(&image->size_of_image, sizeof(uint32_t), 1, fp);
    fread(&image->x_resolution, sizeof(uint32_t), 1, fp);
    fread(&image->y_resolution, sizeof(uint32_t), 1, fp);
    fread(&image->number_of_colors, sizeof(uint32_t), 1, fp);
    fread(&image->important_colors, sizeof(uint32_t), 1, fp);

    // Read the data
    fread(image->data, sizeof(uint8_t), image->size_of_image, fp);

    // Close the file
    fclose(fp);

    return 0;
}

// Function to write the image to a file
int write_image(const char *filename, image_t *image)
{
    // Open the file
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        return 1;
    }

    // Write the header
    fwrite(&image->magic_number, sizeof(uint32_t), 1, fp);
    fwrite(&image->file_size, sizeof(uint32_t), 1, fp);
    fwrite(&image->reserved1, sizeof(uint32_t), 1, fp);
    fwrite(&image->reserved2, sizeof(uint32_t), 1, fp);
    fwrite(&image->offset, sizeof(uint32_t), 1, fp);
    fwrite(&image->header_size, sizeof(uint32_t), 1, fp);
    fwrite(&image->width, sizeof(uint32_t), 1, fp);
    fwrite(&image->height, sizeof(uint32_t), 1, fp);
    fwrite(&image->planes, sizeof(uint16_t), 1, fp);
    fwrite(&image->bit_count, sizeof(uint16_t), 1, fp);
    fwrite(&image->compression, sizeof(uint32_t), 1, fp);
    fwrite(&image->size_of_image, sizeof(uint32_t), 1, fp);
    fwrite(&image->x_resolution, sizeof(uint32_t), 1, fp);
    fwrite(&image->y_resolution, sizeof(uint32_t), 1, fp);
    fwrite(&image->number_of_colors, sizeof(uint32_t), 1, fp);
    fwrite(&image->important_colors, sizeof(uint32_t), 1, fp);

    // Write the data
    fwrite(image->data, sizeof(uint8_t), image->size_of_image, fp);

    // Close the file
    fclose(fp);

    return 0;
}

// Function to hide the message in the image
int hide_message(image_t *image, message_t *message)
{
    // Check if the message is too large
    if (message->size > image->size_of_image) {
        return 1;
    }

    // Embed the message in the image
    for (int i = 0; i < message->size; i++) {
        for (int j = 0; j < BITS_PER_PIXEL; j++) {
            image->data[i * CHANNELS_PER_PIXEL + j] = (image->data[i * CHANNELS_PER_PIXEL + j] & ~(1 << j)) | ((message->data[i] >> j) & 1 << j);
        }
    }

    return 0;
}

// Function to extract the message from the image
int extract_message(image_t *image, message_t *message)
{
    // Extract the message from the image
    for (int i = 0; i < message->size; i++) {
        for (int j = 0; j < BITS_PER_PIXEL; j++) {
            message->data[i] |= (image->data[i * CHANNELS_PER_PIXEL + j] >> j) & 1 << j;
        }
    }

    return 0;
}

// Function to test the program
int main(void)
{
    // Read the image from a file
    image_t image;
    int ret = read_image("image.bmp", &image);
    if (ret != 0) {
        return 1;
    }

    // Hide the message in the image
    message_t message;
    message.size = 10;
    strcpy(message.data, "Hello world!");
    ret = hide_message(&image, &message);
    if (ret != 0) {
        return 1;
    }

    // Write the image to a file
    ret = write_image("stego.bmp", &image);
    if (ret != 0) {
        return 1;
    }

    // Extract the message from the image
    message_t extracted_message;
    ret = extract_message(&image, &extracted_message);
    if (ret != 0) {
        return 1;
    }

    // Print the extracted message
    printf("Extracted message: %s\n", extracted_message.data);

    return 0;
}