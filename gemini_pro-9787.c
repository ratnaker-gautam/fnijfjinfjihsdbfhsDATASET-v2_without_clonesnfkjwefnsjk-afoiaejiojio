//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to represent an image
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Function to load an image from a file
Image *loadImage(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return NULL;
    }

    // Read the header
    unsigned char header[18];
    if (fread(header, sizeof(header), 1, file) != 1) {
        fprintf(stderr, "Error reading header from file: %s\n", filename);
        fclose(file);
        return NULL;
    }

    // Check if the file is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: File is not a valid BMP file\n");
        fclose(file);
        return NULL;
    }

    // Get the width and height of the image
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    Image *image = malloc(sizeof(Image));
    if (!image) {
        fprintf(stderr, "Error allocating memory for image\n");
        fclose(file);
        return NULL;
    }

    image->width = width;
    image->height = height;
    image->data = malloc(width * height * 3);
    if (!image->data) {
        fprintf(stderr, "Error allocating memory for image data\n");
        free(image);
        fclose(file);
        return NULL;
    }

    // Read the image data
    if (fread(image->data, width * height * 3, 1, file) != 1) {
        fprintf(stderr, "Error reading image data from file: %s\n", filename);
        free(image->data);
        free(image);
        fclose(file);
        return NULL;
    }

    // Close the file
    fclose(file);

    // Return the image
    return image;
}

// Function to convert an image to ASCII art
char *imageToAscii(Image *image) {
    // Create a 2D array to store the ASCII art
    char **ascii = malloc(image->height * sizeof(char *));
    for (int i = 0; i < image->height; i++) {
        ascii[i] = malloc(image->width * sizeof(char));
    }

    // Convert each pixel to an ASCII character
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            // Get the average color of the pixel
            int r = image->data[(y * image->width + x) * 3 + 2];
            int g = image->data[(y * image->width + x) * 3 + 1];
            int b = image->data[(y * image->width + x) * 3 + 0];
            int avg = (r + g + b) / 3;

            // Convert the average color to an ASCII character
            char c;
            if (avg < 64) {
                c = ' ';
            } else if (avg < 128) {
                c = '.';
            } else if (avg < 192) {
                c = ':';
            } else if (avg < 256) {
                c = '*';
            }

            // Set the ASCII character in the 2D array
            ascii[y][x] = c;
        }
    }

    // Convert the 2D array to a string
    char *str = malloc(image->height * image->width * sizeof(char));
    for (int i = 0; i < image->height; i++) {
        for (int j = 0; j < image->width; j++) {
            str[i * image->width + j] = ascii[i][j];
        }
    }

    // Free the memory allocated for the 2D array
    for (int i = 0; i < image->height; i++) {
        free(ascii[i]);
    }
    free(ascii);

    // Return the string
    return str;
}

// Function to print the ASCII art to the console
void printAscii(char *ascii, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf("%c", ascii[y * width + x]);
        }
        printf("\n");
    }
}

// Function to free the memory allocated for an image
void freeImage(Image *image) {
    if (image) {
        if (image->data) {
            free(image->data);
        }
        free(image);
    }
}

// Main function
int main(int argc, char **argv) {
    // Check if the user specified an image file
    if (argc < 2) {
        fprintf(stderr, "Error: No image file specified\n");
        return 1;
    }

    // Load the image from the file
    Image *image = loadImage(argv[1]);
    if (!image) {
        return 1;
    }

    // Convert the image to ASCII art
    char *ascii = imageToAscii(image);

    // Print the ASCII art to the console
    printAscii(ascii, image->width, image->height);

    // Free the memory allocated for the image
    freeImage(image);

    // Free the memory allocated for the ASCII art
    free(ascii);

    return 0;
}