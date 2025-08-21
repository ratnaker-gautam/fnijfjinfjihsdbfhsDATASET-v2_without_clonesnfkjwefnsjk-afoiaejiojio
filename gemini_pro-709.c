//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

int main() {
    // Read the image from a file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        perror("Error opening image file");
        return EXIT_FAILURE;
    }

    // Get the image dimensions
    int width, height;
    fread(&width, sizeof(int), 1, fp);
    fread(&height, sizeof(int), 1, fp);

    // Create a 2D array to store the image data
    unsigned char image[HEIGHT][WIDTH];
    for (int i = 0; i < height; i++) {
        fread(image[i], sizeof(unsigned char), width, fp);
    }

    // Close the image file
    fclose(fp);

    // Convert the image to ASCII art
    char asciiArt[HEIGHT][WIDTH];
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            // Calculate the average brightness of the pixel
            double brightness = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    int x = j + k;
                    int y = i + l;
                    if (x >= 0 && x < width && y >= 0 && y < height) {
                        brightness += image[y][x];
                    }
                }
            }
            brightness /= 9;

            // Convert the average brightness to an ASCII character
            char character;
            if (brightness < 32) {
                character = '@';
            } else if (brightness < 64) {
                character = '%';
            } else if (brightness < 96) {
                character = '#';
            } else if (brightness < 128) {
                character = '*';
            } else if (brightness < 160) {
                character = '+';
            } else if (brightness < 192) {
                character = '=';
            } else if (brightness < 224) {
                character = '-';
            } else {
                character = ' ';
            }

            // Store the ASCII character in the output array
            asciiArt[i][j] = character;
        }
    }

    // Print the ASCII art to the console
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", asciiArt[i][j]);
        }
        printf("\n");
    }

    return EXIT_SUCCESS;
}