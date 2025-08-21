//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

// Define the ASCII characters used to represent the image
char *ascii_chars = " .,-~:;=!*#$@";

// Read the image from a file
unsigned char *read_image(const char *filename, int *width, int *height) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[18];
    if (fread(header, 1, 18, file) != 18) {
        fprintf(stderr, "Error reading header: %s\n", filename);
        fclose(file);
        return NULL;
    }

    // Check if the file is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: File is not a BMP file: %s\n", filename);
        fclose(file);
        return NULL;
    }

    // Get the width and height of the image
    *width = *(int *)&header[18];
    *height = *(int *)&header[22];

    // Check if the image is too large
    if (*width > MAX_WIDTH || *height > MAX_HEIGHT) {
        fprintf(stderr, "Error: Image is too large: %d x %d\n", *width, *height);
        fclose(file);
        return NULL;
    }

    // Allocate memory for the image data
    unsigned char *data = malloc(*width * *height);
    if (data == NULL) {
        fprintf(stderr, "Error allocating memory for image data: %d x %d\n", *width, *height);
        fclose(file);
        return NULL;
    }

    // Read the image data
    if (fread(data, 1, *width * *height, file) != *width * *height) {
        fprintf(stderr, "Error reading image data: %s\n", filename);
        free(data);
        fclose(file);
        return NULL;
    }

    // Close the file
    fclose(file);

    // Return the image data
    return data;
}

// Convert the image to ASCII art
char *convert_image_to_ascii(unsigned char *data, int width, int height) {
    // Allocate memory for the ASCII art string
    char *ascii_art = malloc(width * height + 1);
    if (ascii_art == NULL) {
        fprintf(stderr, "Error allocating memory for ASCII art string: %d x %d\n", width, height);
        return NULL;
    }

    // Initialize the ASCII art string
    memset(ascii_art, ' ', width * height);
    ascii_art[width * height] = '\0';

    // Convert each pixel of the image to an ASCII character
    for (int i = 0; i < width * height; i++) {
        int index = data[i] / 256.0 * (strlen(ascii_chars) - 1);
        ascii_art[i] = ascii_chars[index];
    }

    // Return the ASCII art string
    return ascii_art;
}

// Write the ASCII art to a file
void write_ascii_art_to_file(const char *filename, char *ascii_art, int width, int height) {
    // Open the file
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    // Write the ASCII art to the file
    fwrite(ascii_art, 1, width * height, file);

    // Close the file
    fclose(file);
}

// Main function
int main(int argc, char **argv) {
    // Check the command line arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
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
    write_ascii_art_to_file(argv[2], ascii_art, width, height);

    // Free the memory allocated for the image data and ASCII art string
    free(data);
    free(ascii_art);

    // Return success
    return 0;
}