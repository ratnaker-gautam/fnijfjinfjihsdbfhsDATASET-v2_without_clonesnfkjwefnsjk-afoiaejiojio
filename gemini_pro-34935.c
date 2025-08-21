//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

int main() {
    // Open the input image file
    FILE *input_file = fopen("input.bmp", "rb");
    if (input_file == NULL) {
        printf("Error opening the input image file.\n");
        return 1;
    }

    // Read the BMP header
    unsigned char header[54];
    fread(header, sizeof(header), 1, input_file);

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        printf("Error: The file is not a valid BMP file.\n");
        return 1;
    }

    // Get the image width and height
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Check if the image is too large
    if (width > MAX_WIDTH || height > MAX_HEIGHT) {
        printf("Error: The image is too large.\n");
        return 1;
    }

    // Read the pixel data
    unsigned char *pixels = malloc(width * height * 3);
    fread(pixels, sizeof(unsigned char), width * height * 3, input_file);

    // Close the input image file
    fclose(input_file);

    // Apply the image filter
    for (int i = 0; i < width * height; i++) {
        // Get the red, green, and blue values of the pixel
        unsigned char red = pixels[i * 3 + 2];
        unsigned char green = pixels[i * 3 + 1];
        unsigned char blue = pixels[i * 3];

        // Apply the filter to the pixel
        red = (red * 0.393) + (green * 0.769) + (blue * 0.189);
        green = (red * 0.349) + (green * 0.686) + (blue * 0.168);
        blue = (red * 0.272) + (green * 0.534) + (blue * 0.131);

        // Set the new red, green, and blue values of the pixel
        pixels[i * 3 + 2] = red;
        pixels[i * 3 + 1] = green;
        pixels[i * 3] = blue;
    }

    // Open the output image file
    FILE *output_file = fopen("output.bmp", "wb");
    if (output_file == NULL) {
        printf("Error opening the output image file.\n");
        return 1;
    }

    // Write the BMP header
    fwrite(header, sizeof(header), 1, output_file);

    // Write the pixel data
    fwrite(pixels, sizeof(unsigned char), width * height * 3, output_file);

    // Close the output image file
    fclose(output_file);

    // Free the allocated memory
    free(pixels);

    return 0;
}