//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

// Define the number of ASCII characters to use
#define NUM_CHARS 70

// Define the ASCII characters to use
char chars[] = " .:-;+=*#%@@";

// Read the image from a file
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
char *convert_image(unsigned char *data, int width, int height) {
    // Allocate memory for the ASCII art
    char *art = malloc(width * height + 1);
    if (art == NULL) {
        perror("Error allocating memory");
        exit(1);
    }

    // Convert each pixel to an ASCII character
    for (int i = 0; i < width * height; i++) {
        // Calculate the average of the RGB values
        int avg = (data[i * 3] + data[i * 3 + 1] + data[i * 3 + 2]) / 3;

        // Map the average to an ASCII character
        art[i] = chars[avg * NUM_CHARS / 256];
    }

    // Add a newline character to the end of the ASCII art
    art[width * height] = '\n';

    return art;
}

// Print the ASCII art to the console
void print_art(char *art) {
    // Print each line of the ASCII art
    for (int i = 0; i < strlen(art); i++) {
        printf("%c", art[i]);
    }
}

// Free the allocated memory
void free_memory(unsigned char *data, char *art) {
    free(data);
    free(art);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Read the image from the file
    int width, height;
    unsigned char *data = read_image(argv[1], &width, &height);

    // Convert the image to ASCII art
    char *art = convert_image(data, width, height);

    // Print the ASCII art to the console
    print_art(art);

    // Free the allocated memory
    free_memory(data, art);

    return 0;
}