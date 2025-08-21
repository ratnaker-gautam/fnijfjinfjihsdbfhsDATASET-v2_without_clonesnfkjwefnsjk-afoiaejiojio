//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define LSB_MASK 0x01

typedef struct {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} Pixel;

Pixel image[IMAGE_WIDTH][IMAGE_HEIGHT];

void readImage(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening image file");
        exit(EXIT_FAILURE);
    }

    // Read the header
    uint8_t header[54];
    fread(header, sizeof(uint8_t), 54, fp);

    // Read the pixel data
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            fread(&image[i][j], sizeof(Pixel), 1, fp);
        }
    }

    fclose(fp);
}

void writeImage(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error writing image file");
        exit(EXIT_FAILURE);
    }

    // Write the header
    uint8_t header[54];
    fread(header, sizeof(uint8_t), 54, fp);
    fwrite(header, sizeof(uint8_t), 54, fp);

    // Write the pixel data
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            fwrite(&image[i][j], sizeof(Pixel), 1, fp);
        }
    }

    fclose(fp);
}

void hideMessage(char *message, int messageLength) {
    int bitIndex = 0;
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            // Get the current pixel
            Pixel *pixel = &image[i][j];

            // Hide the message bit in the least significant bit of the red channel
            pixel->red &= ~LSB_MASK;
            pixel->red |= (message[bitIndex] & LSB_MASK);

            // Increment the bit index
            bitIndex++;

            // If we have reached the end of the message, stop hiding
            if (bitIndex == messageLength * 8) {
                return;
            }
        }
    }
}

char *extractMessage(int messageLength) {
    int bitIndex = 0;
    char *message = malloc(messageLength + 1);
    for (int i = 0; i < IMAGE_HEIGHT; i++) {
        for (int j = 0; j < IMAGE_WIDTH; j++) {
            // Get the current pixel
            Pixel *pixel = &image[i][j];

            // Extract the message bit from the least significant bit of the red channel
            message[bitIndex / 8] |= (pixel->red & LSB_MASK) << (bitIndex % 8);

            // Increment the bit index
            bitIndex++;

            // If we have reached the end of the message, stop extracting
            if (bitIndex == messageLength * 8) {
                return message;
            }
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 5) {
        printf("Usage: %s <input image> <output image> <message> <message length>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Read the input image
    readImage(argv[1]);

    // Hide the message in the image
    hideMessage(argv[3], atoi(argv[4]));

    // Write the output image
    writeImage(argv[2]);

    // Extract the message from the image
    char *message = extractMessage(atoi(argv[4]));

    // Print the message
    printf("Extracted message: %s\n", message);

    return EXIT_SUCCESS;
}