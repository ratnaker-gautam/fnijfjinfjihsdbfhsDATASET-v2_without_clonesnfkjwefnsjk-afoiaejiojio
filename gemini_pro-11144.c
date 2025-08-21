//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to convert an image to ASCII art
void image_to_ascii(char *filename) {
    // Open the image file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening image file");
        exit(1);
    }

    // Read the image header
    unsigned char header[14];
    fread(header, sizeof(header), 1, fp);

    // Check if the image is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: not a BMP file\n");
        exit(1);
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Read the image data
    unsigned char *data = malloc(width * height * 3);
    fread(data, sizeof(unsigned char), width * height * 3, fp);

    // Close the image file
    fclose(fp);

    // Create an array to store the ASCII art
    char *ascii_art = malloc(width * height + 1);

    // Convert the image data to ASCII art
    for (int i = 0; i < width * height; i++) {
        // Get the RGB values of the pixel
        unsigned char r = data[i * 3];
        unsigned char g = data[i * 3 + 1];
        unsigned char b = data[i * 3 + 2];

        // Convert the RGB values to a grayscale value
        int gray = (r + g + b) / 3;

        // Choose an ASCII character based on the grayscale value
        char c;
        if (gray < 32) {
            c = '#';
        } else if (gray < 64) {
            c = '&';
        } else if (gray < 96) {
            c = '@';
        } else if (gray < 128) {
            c = '%';
        } else if (gray < 160) {
            c = '*';
        } else if (gray < 192) {
            c = '+';
        } else if (gray < 224) {
            c = '=';
        } else {
            c = ' ';
        }

        // Add the ASCII character to the array
        ascii_art[i] = c;
    }

    // Add a newline character to the end of the array
    ascii_art[width * height] = '\0';

    // Print the ASCII art to the console
    printf("%s", ascii_art);

    // Free the memory allocated for the ASCII art
    free(ascii_art);
}

int main(int argc, char *argv[]) {
    // Check if the user has specified an image file
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
        exit(1);
    }

    // Convert the image file to ASCII art
    image_to_ascii(argv[1]);

    return 0;
}