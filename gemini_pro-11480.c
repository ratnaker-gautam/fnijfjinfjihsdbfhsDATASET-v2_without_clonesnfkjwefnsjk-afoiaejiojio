//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Custom ASCII characters for different shades of gray
char *shades[] = {".", ",", "-", "=", "+", "*", "#", "@", "%", "$", "!", ";", ":", ",", ".", " "};

int main(int argc, char *argv[]) {
    // Check if the user has provided an image file
    if (argc < 2) {
        printf("Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    // Open the image file
    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    // Read the image header
    unsigned char header[14];
    fread(header, sizeof(header), 1, fp);

    // Check if the image is a valid BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        printf("Error: Invalid BMP file\n");
        return 1;
    }

    // Get the image dimensions
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Allocate memory for the image data
    unsigned char *data = malloc(width * height * 3);

    // Read the image data
    fread(data, width * height * 3, 1, fp);

    // Close the image file
    fclose(fp);

    // Convert the image to ASCII art
    char *ascii = malloc(width * height + 1);
    int i, j, k, index;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            // Calculate the average brightness of the pixel
            int brightness = 0;
            for (k = 0; k < 3; k++) {
                brightness += data[(i * width + j) * 3 + k];
            }
            brightness /= 3;

            // Find the closest ASCII character to the brightness
            index = (int)round((double)brightness / 255 * (sizeof(shades) / sizeof(char *)));
            ascii[i * width + j] = shades[index];
        }
    }
    ascii[width * height] = '\0';

    // Print the ASCII art to the console
    printf("%s\n", ascii);

    // Free the allocated memory
    free(data);
    free(ascii);

    return 0;
}