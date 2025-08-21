//Code Llama-13B DATASET v1.0 Category: Image to ASCII art converter ; Style: portable
/*
 * C Image to ASCII Art Converter
 *
 * This program converts an image to an ASCII art representation.
 *
 * Usage: ./image_to_ascii_art <image_file>
 *
 * Author: [Your Name]
 * Date: [Current Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define ASCII_CHARS " .:-=+*#%@"

int main(int argc, char *argv[]) {
    // Check if the user provided an image file
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    // Open the image file
    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        fprintf(stderr, "Error: Unable to open file '%s'\n", argv[1]);
        return 1;
    }

    // Read the image file header
    unsigned char header[18];
    fread(header, 1, 18, fp);

    // Check if the image is in PPM format
    if (strncmp((char *)header, "P6", 2) != 0) {
        fprintf(stderr, "Error: Invalid image file format\n");
        fclose(fp);
        return 1;
    }

    // Read the image dimensions
    unsigned int width, height;
    fread(&width, 1, 4, fp);
    fread(&height, 1, 4, fp);

    // Read the image data
    unsigned char *data = malloc(width * height * 3);
    fread(data, 1, width * height * 3, fp);

    // Close the image file
    fclose(fp);

    // Convert the image data to ASCII art
    char *ascii_art = malloc(width * height * 2 + 1);
    for (int i = 0; i < width * height * 3; i += 3) {
        // Get the RGB values of the current pixel
        unsigned char r = data[i];
        unsigned char g = data[i + 1];
        unsigned char b = data[i + 2];

        // Calculate the intensity of the current pixel
        unsigned char intensity = (r + g + b) / 3;

        // Map the intensity to an ASCII character
        int char_index = (intensity * (strlen(ASCII_CHARS) - 1)) / 255;
        ascii_art[i / 3] = ASCII_CHARS[char_index];
    }
    ascii_art[width * height * 2] = '\0';

    // Print the ASCII art
    printf("%s", ascii_art);

    // Free memory
    free(data);
    free(ascii_art);

    return 0;
}