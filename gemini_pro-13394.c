//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the character set to use for the ASCII art
char *charset = "@%#*+=-:. ";

// Read the image data from a file
unsigned char *readImage(const char *filename, int *width, int *height) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Read the header information
    unsigned char header[54];
    fread(header, sizeof(unsigned char), 54, file);

    // Get the width and height of the image
    *width = header[18] | (header[19] << 8);
    *height = header[22] | (header[23] << 8);

    // Check if the image is too large
    if (*width > MAX_WIDTH || *height > MAX_HEIGHT) {
        fprintf(stderr, "Error: Image is too large (%dx%d)\n", *width, *height);
        fclose(file);
        return NULL;
    }

    // Allocate memory for the image data
    unsigned char *data = malloc(*width * *height * 3);
    if (data == NULL) {
        perror("Error allocating memory");
        fclose(file);
        return NULL;
    }

    // Read the image data
    fread(data, sizeof(unsigned char), *width * *height * 3, file);

    // Close the file
    fclose(file);

    // Return the image data
    return data;
}

// Convert the image data to ASCII art
char *imageToASCII(unsigned char *data, int width, int height) {
    // Allocate memory for the ASCII art
    char *ascii = malloc(width * height + 1);
    if (ascii == NULL) {
        perror("Error allocating memory");
        return NULL;
    }

    // Convert the image data to ASCII art
    for (int i = 0; i < width * height; i++) {
        // Get the average color of the pixel
        int r = data[i * 3];
        int g = data[i * 3 + 1];
        int b = data[i * 3 + 2];
        int avg = (r + g + b) / 3;

        // Get the corresponding character from the character set
        char c = charset[avg / 32];

        // Add the character to the ASCII art
        ascii[i] = c;
    }

    // Add a newline character to the end of the ASCII art
    ascii[width * height] = '\0';

    // Return the ASCII art
    return ascii;
}

// Write the ASCII art to a file
void writeASCII(const char *filename, char *ascii, int width, int height) {
    // Open the file
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the ASCII art to the file
    fprintf(file, "%s", ascii);

    // Close the file
    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user specified an input and output file
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        return 1;
    }

    // Read the image data from the input file
    int width, height;
    unsigned char *data = readImage(argv[1], &width, &height);
    if (data == NULL) {
        return 1;
    }

    // Convert the image data to ASCII art
    char *ascii = imageToASCII(data, width, height);
    if (ascii == NULL) {
        free(data);
        return 1;
    }

    // Free the image data
    free(data);

    // Write the ASCII art to the output file
    writeASCII(argv[2], ascii, width, height);

    // Free the ASCII art
    free(ascii);

    return 0;
}