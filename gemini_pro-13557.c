//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} pixel;

int main() {
    // Open the image file
    FILE *image_file = fopen("image.bmp", "rb");
    if (image_file == NULL) {
        perror("Error opening image file");
        return 1;
    }

    // Read the BMP header
    unsigned char header[54];
    if (fread(header, 54, 1, image_file) != 1) {
        perror("Error reading BMP header");
        fclose(image_file);
        return 1;
    }

    // Check if the image is a 24-bit BMP
    if (header[0] != 'B' || header[1] != 'M' || header[28] != 24) {
        fprintf(stderr, "Error: Image is not a 24-bit BMP\n");
        fclose(image_file);
        return 1;
    }

    // Get the dimensions of the image
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the pixel data
    pixel *pixels = malloc(width * height * sizeof(pixel));
    if (pixels == NULL) {
        perror("Error allocating memory for pixel data");
        fclose(image_file);
        return 1;
    }

    // Read the pixel data
    if (fread(pixels, width * height * sizeof(pixel), 1, image_file) != 1) {
        perror("Error reading pixel data");
        free(pixels);
        fclose(image_file);
        return 1;
    }

    // Close the image file
    fclose(image_file);

    // Get the message to hide
    char *message = "Hello, world!";

    // Hide the message in the least significant bit of each pixel's red channel
    for (int i = 0; i < strlen(message); i++) {
        for (int j = 0; j < 8; j++) {
            int bit = (message[i] >> j) & 1;
            pixels[i * 8 + j].red &= ~1;
            pixels[i * 8 + j].red |= bit;
        }
    }

    // Open the output image file
    image_file = fopen("output.bmp", "wb");
    if (image_file == NULL) {
        perror("Error opening output image file");
        free(pixels);
        return 1;
    }

    // Write the BMP header to the output file
    fwrite(header, 54, 1, image_file);

    // Write the pixel data to the output file
    fwrite(pixels, width * height * sizeof(pixel), 1, image_file);

    // Close the output image file
    fclose(image_file);

    // Free the memory allocated for the pixel data
    free(pixels);

    return 0;
}