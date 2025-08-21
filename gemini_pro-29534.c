//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum image size
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the ASCII character set
const char *ascii_chars = " .,-~:;=!*#$@";

// Read an image from a file
unsigned char *read_image(const char *filename, int *width, int *height) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        return NULL;
    }

    // Read the header information
    unsigned char header[14];
    if (fread(header, 1, 14, fp) != 14) {
        fprintf(stderr, "Error: could not read header from file '%s'\n", filename);
        fclose(fp);
        return NULL;
    }

    // Check the header magic number
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: '%s' is not a valid BMP file\n", filename);
        fclose(fp);
        return NULL;
    }

    // Read the image dimensions
    *width = *(int *)&header[18];
    *height = *(int *)&header[22];

    // Check the image dimensions
    if (*width <= 0 || *height <= 0) {
        fprintf(stderr, "Error: '%s' has invalid dimensions\n", filename);
        fclose(fp);
        return NULL;
    }

    // Allocate memory for the image data
    unsigned char *data = malloc(*width * *height * 3);
    if (data == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(data, 1, *width * *height * 3, fp) != *width * *height * 3) {
        fprintf(stderr, "Error: could not read image data from file '%s'\n", filename);
        fclose(fp);
        free(data);
        return NULL;
    }

    fclose(fp);

    return data;
}

// Convert an image to ASCII art
char *convert_image_to_ascii(unsigned char *data, int width, int height) {
    // Allocate memory for the ASCII art
    char *ascii_art = malloc(width * height + 1);
    if (ascii_art == NULL) {
        fprintf(stderr, "Error: could not allocate memory for ASCII art\n");
        return NULL;
    }

    // Convert each pixel to an ASCII character
    for (int i = 0; i < width * height; i++) {
        // Get the average of the RGB values
        int average = (data[i * 3] + data[i * 3 + 1] + data[i * 3 + 2]) / 3;

        // Find the closest ASCII character
        int index = (average * strlen(ascii_chars)) / 255;

        // Store the ASCII character in the array
        ascii_art[i] = ascii_chars[index];
    }

    // Add a newline character at the end of the string
    ascii_art[width * height] = '\0';

    return ascii_art;
}

// Write the ASCII art to a file
void write_ascii_art_to_file(const char *filename, char *ascii_art, int width, int height) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        return;
    }

    // Write the ASCII art to the file
    fprintf(fp, "%s", ascii_art);

    fclose(fp);
}

// Main function
int main(int argc, char **argv) {
    // Check the number of arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_image> <output_ascii>\n", argv[0]);
        return 1;
    }

    // Read the input image
    int width, height;
    unsigned char *data = read_image(argv[1], &width, &height);
    if (data == NULL) {
        return 1;
    }

    // Convert the image to ASCII art
    char *ascii_art = convert_image_to_ascii(data, width, height);
    if (ascii_art == NULL) {
        free(data);
        return 1;
    }

    // Write the ASCII art to a file
    write_ascii_art_to_file(argv[2], ascii_art, width, height);

    // Free the memory
    free(data);
    free(ascii_art);

    return 0;
}