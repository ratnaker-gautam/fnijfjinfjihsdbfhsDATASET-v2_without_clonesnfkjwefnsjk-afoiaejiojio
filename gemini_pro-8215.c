//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the number of ASCII characters to use
#define NUM_ASCII_CHARS 70

// Define the ASCII characters to use
char ascii_chars[] = " .:-=+*#%@";

// Read the image from a file
unsigned char *read_image(char *filename, int *width, int *height) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    // Read the header of the image
    unsigned char header[18];
    fread(header, 18, 1, fp);

    // Check if the image is a BMP image
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: %s is not a BMP image\n", filename);
        fclose(fp);
        return NULL;
    }

    // Get the width and height of the image
    *width = *(int *)&header[18];
    *height = *(int *)&header[22];

    // Check if the image is too large
    if (*width > MAX_WIDTH || *height > MAX_HEIGHT) {
        fprintf(stderr, "Error: %s is too large\n", filename);
        fclose(fp);
        return NULL;
    }

    // Allocate memory for the image data
    unsigned char *data = (unsigned char *)malloc(*width * *height * 3);
    if (data == NULL) {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    fread(data, *width * *height * 3, 1, fp);

    // Close the file
    fclose(fp);

    return data;
}

// Convert the image to ASCII art
char *convert_image_to_ascii(unsigned char *data, int width, int height) {
    // Allocate memory for the ASCII art
    char *ascii_art = (char *)malloc(width * height + 1);
    if (ascii_art == NULL) {
        fprintf(stderr, "Error allocating memory for ASCII art\n");
        return NULL;
    }

    // Convert the image data to ASCII art
    for (int i = 0; i < width * height; i++) {
        // Get the average of the red, green, and blue values
        int avg = (data[i * 3] + data[i * 3 + 1] + data[i * 3 + 2]) / 3;

        // Find the corresponding ASCII character
        int index = (int)round(((double)avg / 255) * (NUM_ASCII_CHARS - 1));

        // Store the ASCII character in the ASCII art
        ascii_art[i] = ascii_chars[index];
    }

    // Terminate the ASCII art with a null character
    ascii_art[width * height] = '\0';

    return ascii_art;
}

// Write the ASCII art to a file
void write_ascii_art(char *ascii_art, int width, int height, char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return;
    }

    // Write the ASCII art to the file
    fprintf(fp, "%s", ascii_art);

    // Close the file
    fclose(fp);
}

// Main function
int main(int argc, char **argv) {
    // Check if the user has provided an input image file
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input image file>\n", argv[0]);
        return 1;
    }

    // Check if the user has provided an output ASCII art file
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input image file> <output ASCII art file>\n", argv[0]);
        return 1;
    }

    // Read the image from the file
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

    // Write the ASCII art to the file
    write_ascii_art(ascii_art, width, height, argv[2]);

    // Free the memory allocated for the image data and the ASCII art
    free(data);
    free(ascii_art);

    return 0;
}