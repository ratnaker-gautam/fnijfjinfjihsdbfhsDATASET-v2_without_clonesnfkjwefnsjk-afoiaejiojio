//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: lively
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1000
#define MAX_HEIGHT 1000

// Define the number of ASCII characters to use
#define NUM_ASCII_CHARS 70

// Define the ASCII characters to use
char ascii_chars[] = ".,-~:;=!*#$%@";

// Read an image from a file
unsigned char *read_image(const char *filename, int *width, int *height) {
    // Open the file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 1, 54, fp) != 54) {
        perror("Error reading header");
        fclose(fp);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: not a valid BMP file\n");
        fclose(fp);
        return NULL;
    }

    // Get the width and height of the image
    *width = *(int *)&header[18];
    *height = *(int *)&header[22];

    // Check if the image is too large
    if (*width > MAX_WIDTH || *height > MAX_HEIGHT) {
        fprintf(stderr, "Error: image is too large\n");
        fclose(fp);
        return NULL;
    }

    // Allocate memory for the image data
    unsigned char *data = (unsigned char *)malloc(*width * *height * 3);
    if (data == NULL) {
        perror("Error allocating memory for image data");
        fclose(fp);
        return NULL;
    }

    // Read the image data
    if (fread(data, 1, *width * *height * 3, fp) != *width * *height * 3) {
        perror("Error reading image data");
        fclose(fp);
        free(data);
        return NULL;
    }

    // Close the file
    fclose(fp);

    // Return the image data
    return data;
}

// Convert an image to ASCII art
char *image_to_ascii(unsigned char *data, int width, int height) {
    // Allocate memory for the ASCII art
    char *ascii_art = (char *)malloc(width * height + 1);
    if (ascii_art == NULL) {
        perror("Error allocating memory for ASCII art");
        return NULL;
    }

    // Convert the image data to ASCII art
    for (int i = 0; i < width * height; i++) {
        // Get the RGB values of the pixel
        int r = data[i * 3 + 2];
        int g = data[i * 3 + 1];
        int b = data[i * 3 + 0];

        // Convert the RGB values to a grayscale value
        int gray = (r + g + b) / 3;

        // Get the ASCII character that corresponds to the grayscale value
        int index = (int)round((double)gray / 255 * (NUM_ASCII_CHARS - 1));
        ascii_art[i] = ascii_chars[index];
    }

    // Add a newline character to the end of the ASCII art
    ascii_art[width * height] = '\n';

    // Return the ASCII art
    return ascii_art;
}

// Write ASCII art to a file
void write_ascii_art(const char *filename, char *ascii_art, int width, int height) {
    // Open the file
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        return;
    }

    // Write the ASCII art to the file
    fwrite(ascii_art, 1, width * height + 1, fp);

    // Close the file
    fclose(fp);
}

// Main function
int main(int argc, char **argv) {
    // Check if the user has provided enough arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_image> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Read the input image
    int width, height;
    unsigned char *data = read_image(argv[1], &width, &height);
    if (data == NULL) {
        return EXIT_FAILURE;
    }

    // Convert the image to ASCII art
    char *ascii_art = image_to_ascii(data, width, height);
    if (ascii_art == NULL) {
        free(data);
        return EXIT_FAILURE;
    }

    // Write the ASCII art to a file
    write_ascii_art(argv[2], ascii_art, width, height);

    // Free the memory allocated for the image data and ASCII art
    free(data);
    free(ascii_art);

    return EXIT_SUCCESS;
}