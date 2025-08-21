//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

int main() {
    // Read the image from a file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening image file\n");
        return 1;
    }

    // Get the image dimensions
    int width, height;
    fread(&width, sizeof(int), 1, fp);
    fread(&height, sizeof(int), 1, fp);

    // Create a 2D array to store the pixel values
    unsigned char pixels[MAX_HEIGHT][MAX_WIDTH];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            fread(&pixels[i][j], sizeof(unsigned char), 1, fp);
        }
    }

    // Close the image file
    fclose(fp);

    // Convert the image to ASCII art
    char ascii_art[MAX_HEIGHT][MAX_WIDTH];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            // Convert the pixel value to a character
            char c;
            if (pixels[i][j] < 64) {
                c = ' ';
            } else if (pixels[i][j] < 128) {
                c = '.';
            } else if (pixels[i][j] < 192) {
                c = ':';
            } else {
                c = '#';
            }
            ascii_art[i][j] = c;
        }
    }

    // Print the ASCII art to the console
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", ascii_art[i][j]);
        }
        printf("\n");
    }

    return 0;
}