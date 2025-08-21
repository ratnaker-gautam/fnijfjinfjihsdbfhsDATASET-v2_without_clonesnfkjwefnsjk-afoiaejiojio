//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    // Open the image file
    FILE *fp = fopen("image.jpg", "rb");
    if (fp == NULL) {
        printf("Error opening image file\n");
        return 1;
    }

    // Get the image dimensions
    int width, height;
    fread(&width, sizeof(int), 1, fp);
    fread(&height, sizeof(int), 1, fp);

    // Allocate memory for the image data
    unsigned char *data = malloc(width * height * 3);
    if (data == NULL) {
        printf("Error allocating memory for image data\n");
        fclose(fp);
        return 1;
    }

    // Read the image data
    fread(data, sizeof(unsigned char), width * height * 3, fp);

    // Close the image file
    fclose(fp);

    // Convert the image to ASCII art
    char *ascii_art = malloc(width * height);
    if (ascii_art == NULL) {
        printf("Error allocating memory for ASCII art\n");
        free(data);
        return 1;
    }

    for (int i = 0; i < width * height; i++) {
        // Get the RGB values of the pixel
        unsigned char r = data[i * 3];
        unsigned char g = data[i * 3 + 1];
        unsigned char b = data[i * 3 + 2];

        // Convert the RGB values to a grayscale value
        unsigned char gray = (r + g + b) / 3;

        // Get the ASCII character that corresponds to the grayscale value
        char c;
        if (gray < 32) {
            c = ' ';
        } else if (gray < 64) {
            c = '.';
        } else if (gray < 96) {
            c = ',';
        } else if (gray < 128) {
            c = '-';
        } else if (gray < 160) {
            c = '=';
        } else if (gray < 192) {
            c = '+';
        } else if (gray < 224) {
            c = '*';
        } else {
            c = '#';
        }

        // Store the ASCII character in the ASCII art string
        ascii_art[i] = c;
    }

    // Print the ASCII art to the console
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", ascii_art[i * width + j]);
        }
        printf("\n");
    }

    // Free the memory allocated for the image data and the ASCII art string
    free(data);
    free(ascii_art);

    return 0;
}