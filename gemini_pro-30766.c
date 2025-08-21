//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store the ASCII art
typedef struct {
    char *data;
    int width;
    int height;
} ASCIIArt;

// Function to create a new ASCII art object
ASCIIArt *createASCIIArt(int width, int height) {
    ASCIIArt *art = malloc(sizeof(ASCIIArt));
    art->width = width;
    art->height = height;
    art->data = malloc(width * height);
    return art;
}

// Function to free the memory allocated for an ASCII art object
void destroyASCIIArt(ASCIIArt *art) {
    free(art->data);
    free(art);
}

// Function to convert an image to ASCII art
ASCIIArt *imageToASCII(const char *filename) {
    // Open the image file
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    // Read the image header
    unsigned char header[18];
    if (fread(header, 1, 18, file) != 18) {
        fprintf(stderr, "Error: could not read image header\n");
        fclose(file);
        return NULL;
    }

    // Check if the image is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file is not a BMP file\n");
        fclose(file);
        return NULL;
    }

    // Get the image width and height
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Create a new ASCII art object
    ASCIIArt *art = createASCIIArt(width, height);

    // Read the image data
    unsigned char *data = malloc(width * height * 3);
    if (fread(data, 1, width * height * 3, file) != width * height * 3) {
        fprintf(stderr, "Error: could not read image data\n");
        fclose(file);
        destroyASCIIArt(art);
        free(data);
        return NULL;
    }

    // Close the image file
    fclose(file);

    // Convert the image data to ASCII art
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Get the pixel color
            unsigned char r = data[y * width * 3 + x * 3];
            unsigned char g = data[y * width * 3 + x * 3 + 1];
            unsigned char b = data[y * width * 3 + x * 3 + 2];

            // Convert the pixel color to a grayscale value
            unsigned char grayscale = (r + g + b) / 3;

            // Get the corresponding ASCII character
            char c = "#@"[grayscale / 32];

            // Set the ASCII character in the art object
            art->data[y * width + x] = c;
        }
    }

    // Free the memory allocated for the image data
    free(data);

    // Return the ASCII art object
    return art;
}

// Function to print an ASCII art object to the console
void printASCIIArt(const ASCIIArt *art) {
    for (int y = 0; y < art->height; y++) {
        for (int x = 0; x < art->width; x++) {
            printf("%c", art->data[y * art->width + x]);
        }
        printf("\n");
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user provided an image file name
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    // Convert the image to ASCII art
    ASCIIArt *art = imageToASCII(argv[1]);
    if (!art) {
        return 1;
    }

    // Print the ASCII art to the console
    printASCIIArt(art);

    // Free the memory allocated for the ASCII art object
    destroyASCIIArt(art);

    return 0;
}