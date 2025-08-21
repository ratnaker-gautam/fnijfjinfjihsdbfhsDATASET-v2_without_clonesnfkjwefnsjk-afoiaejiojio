//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the characters used to create the ASCII art
char *characters = ".,-~:;=!*#$@";

// Read the image from the specified file
unsigned char *read_image(char *filename, int *width, int *height) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Read the header information
    unsigned char header[18];
    fread(header, sizeof(unsigned char), 18, fp);

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: Invalid BMP file\n");
        exit(1);
    }

    // Read the width and height of the image
    *width = *(int *)&header[18];
    *height = *(int *)&header[22];

    // Allocate memory for the image data
    unsigned char *data = malloc(*width * *height * 3);
    if (data == NULL) {
        perror("Error allocating memory");
        exit(1);
    }

    // Read the image data
    fread(data, sizeof(unsigned char), *width * *height * 3, fp);

    // Close the file
    fclose(fp);

    return data;
}

// Convert the image to ASCII art
char *image_to_ascii(unsigned char *data, int width, int height) {
    // Allocate memory for the ASCII art
    char *ascii = malloc(width * height + 1);
    if (ascii == NULL) {
        perror("Error allocating memory");
        exit(1);
    }

    // Convert each pixel to an ASCII character
    for (int i = 0; i < width * height; i++) {
        // Calculate the average color of the pixel
        int r = data[i * 3 + 0];
        int g = data[i * 3 + 1];
        int b = data[i * 3 + 2];
        int avg = (r + g + b) / 3;

        // Convert the average color to an ASCII character
        char c = characters[avg / 25];

        // Store the ASCII character in the output string
        ascii[i] = c;
    }

    // Terminate the output string with a null character
    ascii[width * height] = '\0';

    return ascii;
}

// Write the ASCII art to the specified file
void write_ascii(char *ascii, int width, int height, char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Write the ASCII art to the file
    fprintf(fp, "%s", ascii);

    // Close the file
    fclose(fp);
}

// Main function
int main(int argc, char *argv[]) {
    // Check the command line arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input image> <output file>\n", argv[0]);
        exit(1);
    }

    // Read the image from the specified file
    int width, height;
    unsigned char *data = read_image(argv[1], &width, &height);

    // Convert the image to ASCII art
    char *ascii = image_to_ascii(data, width, height);

    // Write the ASCII art to the specified file
    write_ascii(ascii, width, height, argv[2]);

    // Free the memory allocated for the image data and the ASCII art
    free(data);
    free(ascii);

    return 0;
}