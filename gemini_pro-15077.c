//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum width and height of the image
#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

// Define the number of shades of gray to use
#define NUM_SHADES 256

// Define the characters to use for each shade of gray
static char *shades[NUM_SHADES];

// Function to load an image from a file
int load_image(const char *filename, unsigned char **image, int *width, int *height) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (!file) {
        return -1;
    }

    // Read the header
    unsigned char header[54];
    if (fread(header, 1, 54, file) != 54) {
        fclose(file);
        return -1;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fclose(file);
        return -1;
    }

    // Get the width and height of the image
    *width = *(int *)&header[18];
    *height = *(int *)&header[22];

    // Allocate memory for the image data
    *image = (unsigned char *)malloc(*width * *height);
    if (!*image) {
        fclose(file);
        return -1;
    }

    // Read the image data
    if (fread(*image, 1, *width * *height, file) != *width * *height) {
        fclose(file);
        free(*image);
        return -1;
    }

    // Close the file
    fclose(file);

    return 0;
}

// Function to convert an image to ASCII art
int image_to_ascii_art(const unsigned char *image, int width, int height) {
    // Create a 2D array to store the ASCII art
    char **ascii_art = (char **)malloc(height * sizeof(char *));
    if (!ascii_art) {
        return -1;
    }
    for (int i = 0; i < height; i++) {
        ascii_art[i] = (char *)malloc(width * sizeof(char));
        if (!ascii_art[i]) {
            for (int j = 0; j < i; j++) {
                free(ascii_art[j]);
            }
            free(ascii_art);
            return -1;
        }
    }

    // Convert the image to ASCII art
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            // Get the shade of gray of the pixel
            int shade = image[i * width + j];

            // Get the character to use for the shade of gray
            char character = shades[shade];

            // Set the character in the ASCII art array
            ascii_art[i][j] = character;
        }
    }

    // Print the ASCII art to the console
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", ascii_art[i][j]);
        }
        printf("\n");
    }

    // Free the memory allocated for the ASCII art
    for (int i = 0; i < height; i++) {
        free(ascii_art[i]);
    }
    free(ascii_art);

    return 0;
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user has specified an image file
    if (argc != 2) {
        printf("Usage: %s <image file>\n", argv[0]);
        return -1;
    }

    // Load the image from the file
    unsigned char *image;
    int width, height;
    if (load_image(argv[1], &image, &width, &height) != 0) {
        printf("Error loading image: %s\n", argv[1]);
        return -1;
    }

    // Generate the characters to use for each shade of gray
    for (int i = 0; i < NUM_SHADES; i++) {
        shades[i] = (char *)malloc(2);
        if (!shades[i]) {
            for (int j = 0; j < i; j++) {
                free(shades[j]);
            }
            return -1;
        }
        shades[i][0] = (char)i;
        shades[i][1] = '\0';
    }

    // Convert the image to ASCII art
    if (image_to_ascii_art(image, width, height) != 0) {
        printf("Error converting image to ASCII art\n");
        return -1;
    }

    // Free the memory allocated for the image
    free(image);

    return 0;
}