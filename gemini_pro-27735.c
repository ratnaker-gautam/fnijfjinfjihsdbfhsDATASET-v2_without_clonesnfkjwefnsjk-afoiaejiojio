//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert an image to ASCII art
char *image_to_ascii(const char *image_path) {
    // Open the image file
    FILE *image_file = fopen(image_path, "rb");
    if (image_file == NULL) {
        fprintf(stderr, "Error: could not open image file %s\n", image_path);
        return NULL;
    }

    // Read the image header
    unsigned char header[14];
    if (fread(header, sizeof(header), 1, image_file) != 1) {
        fprintf(stderr, "Error: could not read image header\n");
        fclose(image_file);
        return NULL;
    }

    // Check if the image is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: image is not a BMP file\n");
        fclose(image_file);
        return NULL;
    }

    // Get the image dimensions
    unsigned int width = *(unsigned int *)&header[18];
    unsigned int height = *(unsigned int *)&header[22];

    // Read the image data
    unsigned char *image_data = malloc(width * height);
    if (image_data == NULL) {
        fprintf(stderr, "Error: could not allocate memory for image data\n");
        fclose(image_file);
        return NULL;
    }
    if (fread(image_data, width * height, 1, image_file) != 1) {
        fprintf(stderr, "Error: could not read image data\n");
        fclose(image_file);
        free(image_data);
        return NULL;
    }

    // Close the image file
    fclose(image_file);

    // Convert the image data to ASCII art
    char *ascii_art = malloc(width * height + 1);
    if (ascii_art == NULL) {
        fprintf(stderr, "Error: could not allocate memory for ASCII art\n");
        free(image_data);
        return NULL;
    }
    for (unsigned int i = 0; i < width * height; i++) {
        ascii_art[i] = ". ";
    }
    ascii_art[width * height] = '\0';

    for (unsigned int y = 0; y < height; y++) {
        for (unsigned int x = 0; x < width; x++) {
            unsigned char brightness = image_data[y * width + x];
            if (brightness < 128) {
                ascii_art[y * width + x] = '#';
            }
        }
    }

    // Return the ASCII art
    return ascii_art;
}

// Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image_path>\n", argv[0]);
        return 1;
    }

    // Convert the image to ASCII art
    char *ascii_art = image_to_ascii(argv[1]);
    if (ascii_art == NULL) {
        return 1;
    }

    // Print the ASCII art
    printf("%s", ascii_art);

    // Free the ASCII art
    free(ascii_art);

    return 0;
}