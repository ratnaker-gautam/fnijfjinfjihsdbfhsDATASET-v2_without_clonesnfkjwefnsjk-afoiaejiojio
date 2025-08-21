//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    unsigned char r, g, b;
} Pixel;

int main() {
    // Read the image from a file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Get the image dimensions
    int width, height;
    fread(&width, sizeof(int), 1, fp);
    fread(&height, sizeof(int), 1, fp);

    // Read the image data
    Pixel pixels[WIDTH * HEIGHT];
    fread(pixels, sizeof(Pixel), WIDTH * HEIGHT, fp);

    // Close the file
    fclose(fp);

    // Convert the image to ASCII art
    char ascii_art[WIDTH * HEIGHT];
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        // Get the pixel's brightness
        int brightness = (pixels[i].r + pixels[i].g + pixels[i].b) / 3;

        // Convert the brightness to an ASCII character
        char c;
        if (brightness < 32) {
            c = ' ';
        } else if (brightness < 64) {
            c = ',';
        } else if (brightness < 96) {
            c = ':';
        } else if (brightness < 128) {
            c = '=';
        } else if (brightness < 160) {
            c = '+';
        } else if (brightness < 192) {
            c = '*';
        } else if (brightness < 224) {
            c = '#';
        } else {
            c = '@';
        }

        // Store the ASCII character in the array
        ascii_art[i] = c;
    }

    // Print the ASCII art to the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", ascii_art[i * WIDTH + j]);
        }
        printf("\n");
    }

    return EXIT_SUCCESS;
}