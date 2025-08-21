//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum image size
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the number of ASCII characters to use
#define NUM_CHARS 70

// Define the ASCII characters to use
char chars[] = " .,-~:;=!*#$@";

// Read an image from a file
unsigned char* read_image(char* filename, int* width, int* height) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Read the header information
    unsigned char header[54];
    fread(header, sizeof(unsigned char), 54, fp);

    // Get the image width and height
    *width = header[18] + (header[19] << 8) + (header[20] << 16) + (header[21] << 24);
    *height = header[22] + (header[23] << 8) + (header[24] << 16) + (header[25] << 24);

    // Check if the image is too large
    if (*width > MAX_WIDTH || *height > MAX_HEIGHT) {
        perror("Error: Image is too large");
        exit(1);
    }

    // Allocate memory for the image data
    unsigned char* data = malloc(*width * *height * 3);
    if (data == NULL) {
        perror("Error allocating memory for image data");
        exit(1);
    }

    // Read the image data
    fread(data, sizeof(unsigned char), *width * *height * 3, fp);

    // Close the file
    fclose(fp);

    return data;
}

// Convert an image to ASCII art
char* convert_image(unsigned char* data, int width, int height) {
    // Allocate memory for the ASCII art
    char* art = malloc(width * height);
    if (art == NULL) {
        perror("Error allocating memory for ASCII art");
        exit(1);
    }

    // Convert each pixel to an ASCII character
    for (int i = 0; i < width * height; i++) {
        // Get the average of the red, green, and blue values
        int avg = (data[i * 3] + data[i * 3 + 1] + data[i * 3 + 2]) / 3;

        // Map the average to an ASCII character
        art[i] = chars[avg * NUM_CHARS / 256];
    }

    return art;
}

// Print the ASCII art to the console
void print_art(char* art, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", art[i * width + j]);
        }
        printf("\n");
    }
}

// Free the memory allocated for the image data and ASCII art
void free_memory(unsigned char* data, char* art) {
    free(data);
    free(art);
}

// Main function
int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    // Read the image from a file
    int width, height;
    unsigned char* data = read_image(argv[1], &width, &height);

    // Convert the image to ASCII art
    char* art = convert_image(data, width, height);

    // Print the ASCII art to the console
    print_art(art, width, height);

    // Free the memory allocated for the image data and ASCII art
    free_memory(data, art);

    return 0;
}