//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

int main() {
    // Read the image file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error opening image file\n");
        return 1;
    }

    // Get the image dimensions
    int width, height;
    fread(&width, sizeof(int), 1, fp);
    fread(&height, sizeof(int), 1, fp);

    // Create a 2D array to store the pixel data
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
            // Calculate the brightness of the pixel
            double brightness = pixels[i][j] / 255.0;

            // Convert the brightness to an ASCII character
            char c;
            if (brightness < 0.1) {
                c = ' ';
            } else if (brightness < 0.2) {
                c = ',';
            } else if (brightness < 0.3) {
                c = 'i';
            } else if (brightness < 0.4) {
                c = '!';
            } else if (brightness < 0.5) {
                c = '-';
            } else if (brightness < 0.6) {
                c = '=';
            } else if (brightness < 0.7) {
                c = '*';
            } else if (brightness < 0.8) {
                c = '#';
            } else if (brightness < 0.9) {
                c = '%';
            } else {
                c = '@';
            }

            // Store the ASCII character in the 2D array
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