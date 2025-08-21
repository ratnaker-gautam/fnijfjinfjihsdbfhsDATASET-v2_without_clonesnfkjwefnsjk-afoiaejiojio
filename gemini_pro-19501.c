//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600

typedef unsigned char uchar;
typedef unsigned int uint;

// Allocate memory for a 2D array of uchars
uchar** alloc_image(int width, int height) {
    uchar** image = (uchar**)malloc(height * sizeof(uchar*));
    for (int i = 0; i < height; i++) {
        image[i] = (uchar*)malloc(width * sizeof(uchar));
    }
    return image;
}

// Free the memory allocated for a 2D array of uchars
void free_image(uchar** image, int height) {
    for (int i = 0; i < height; i++) {
        free(image[i]);
    }
    free(image);
}

// Load an image from a file
uchar** load_image(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        return NULL;
    }

    // Read the header
    uint width, height;
    fread(&width, sizeof(uint), 1, file);
    fread(&height, sizeof(uint), 1, file);

    // Allocate memory for the image
    uchar** image = alloc_image(width, height);

    // Read the image data
    fread(image[0], sizeof(uchar), width * height, file);

    fclose(file);

    return image;
}

// Save an image to a file
void save_image(const char* filename, uchar** image, int width, int height) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        return;
    }

    // Write the header
    fwrite(&width, sizeof(uint), 1, file);
    fwrite(&height, sizeof(uint), 1, file);

    // Write the image data
    fwrite(image[0], sizeof(uchar), width * height, file);

    fclose(file);
}

// Convert an image to ASCII art
char** image_to_ascii(uchar** image, int width, int height) {
    // Create a 2D array of characters
    char** ascii = (char**)malloc(height * sizeof(char*));
    for (int i = 0; i < height; i++) {
        ascii[i] = (char*)malloc(width * sizeof(char));
    }

    // Convert each pixel to an ASCII character
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            // Calculate the brightness of the pixel
            double brightness = (double)image[i][j] / 255.0;

            // Choose an ASCII character based on the brightness
            char c;
            if (brightness < 0.1) {
                c = '#';
            } else if (brightness < 0.2) {
                c = '■';
            } else if (brightness < 0.3) {
                c = '□';
            } else if (brightness < 0.4) {
                c = '▓';
            } else if (brightness < 0.5) {
                c = '▒';
            } else if (brightness < 0.6) {
                c = '░';
            } else if (brightness < 0.7) {
                c = ' ';
            } else if (brightness < 0.8) {
                c = ':';
            } else if (brightness < 0.9) {
                c = ',';
            } else {
                c = '.';
            }

            // Write the character to the ASCII array
            ascii[i][j] = c;
        }
    }

    return ascii;
}

// Print an ASCII image to the console
void print_ascii_image(char** ascii, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", ascii[i][j]);
        }
        printf("\n");
    }
}

// Free the memory allocated for an ASCII image
void free_ascii_image(char** ascii, int height) {
    for (int i = 0; i < height; i++) {
        free(ascii[i]);
    }
    free(ascii);
}

int main(int argc, char** argv) {
    // Check if the user specified an input file
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input image file>\n", argv[0]);
        return 1;
    }

    // Load the input image
    uchar** image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    // Convert the image to ASCII art
    char** ascii = image_to_ascii(image, WIDTH, HEIGHT);

    // Print the ASCII image to the console
    print_ascii_image(ascii, WIDTH, HEIGHT);

    // Free the memory allocated for the image and ASCII art
    free_image(image, HEIGHT);
    free_ascii_image(ascii, HEIGHT);

    return 0;
}