//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Image structure
typedef struct {
    int width;
    int height;
    unsigned char *data;
} Image;

// Read an image from a file
Image *read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    Image *image = malloc(sizeof(Image));
    if (image == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image\n");
        fclose(fp);
        return NULL;
    }

    // Read the header
    fread(&image->width, sizeof(int), 1, fp);
    fread(&image->height, sizeof(int), 1, fp);

    // Allocate memory for the image data
    image->data = malloc(image->width * image->height * 3);
    if (image->data == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(fp);
        free(image);
        return NULL;
    }

    // Read the image data
    fread(image->data, image->width * image->height * 3, 1, fp);

    fclose(fp);

    return image;
}

// Free an image
void free_image(Image *image) {
    free(image->data);
    free(image);
}

// Convert an image to ASCII art
char *image_to_ascii(Image *image) {
    // Allocate memory for the ASCII art
    char *ascii_art = malloc(image->width * image->height + 1);
    if (ascii_art == NULL) {
        fprintf(stderr, "Error: could not allocate memory for ASCII art\n");
        return NULL;
    }

    // Convert the image to ASCII art
    int index = 0;
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            // Get the RGB values of the pixel
            int r = image->data[index++];
            int g = image->data[index++];
            int b = image->data[index++];

            // Convert the RGB values to a grayscale value
            int grayscale = (r + g + b) / 3;

            // Convert the grayscale value to an ASCII character
            char character;
            if (grayscale < 32) {
                character = '#';
            } else if (grayscale < 64) {
                character = 'X';
            } else if (grayscale < 96) {
                character = '*';
            } else if (grayscale < 128) {
                character = '.';
            } else if (grayscale < 160) {
                character = ' ';
            } else if (grayscale < 192) {
                character = ':';
            } else if (grayscale < 224) {
                character = ',';
            } else {
                character = ' ';
            }

            // Append the character to the ASCII art
            ascii_art[index++] = character;
        }

        // Append a newline character to the ASCII art
        ascii_art[index++] = '\n';
    }

    // Null-terminate the ASCII art
    ascii_art[index] = '\0';

    return ascii_art;
}

// Print an image to the console
void print_image(Image *image) {
    // Convert the image to ASCII art
    char *ascii_art = image_to_ascii(image);
    if (ascii_art == NULL) {
        fprintf(stderr, "Error: could not convert image to ASCII art\n");
        return;
    }

    // Print the ASCII art to the console
    printf("%s", ascii_art);

    // Free the ASCII art
    free(ascii_art);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user specified an input file
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    // Read the input image
    Image *image = read_image(argv[1]);
    if (image == NULL) {
        return 1;
    }

    // Print the image to the console
    print_image(image);

    // Free the image
    free_image(image);

    return 0;
}