//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the ASCII grayscale characters
char *asciiChars = ".',-=+:;!~^*#%@";

// Convert an image to ASCII art
void imageToAscii(char *filename) {
    // Open the image file
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error opening image file %s\n", filename);
        return;
    }

    // Read the image header
    unsigned char header[18];
    fread(header, 18, 1, fp);

    // Check if the image is a BMP file
    if (header[0] != 'B' || header[1] != 'M') {
        printf("Error: %s is not a BMP file\n", filename);
        fclose(fp);
        return;
    }

    // Get the image width and height
    int width = *(int *)&header[18];
    int height = *(int *)&header[22];

    // Read the image data
    unsigned char *data = (unsigned char *)malloc(width * height * 3);
    fread(data, width * height * 3, 1, fp);

    // Close the image file
    fclose(fp);

    // Convert the image data to ASCII art
    char *asciiArt = (char *)malloc(width * height + 1);
    int index = 0;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            // Get the average color of the pixel
            int r = data[index++];
            int g = data[index++];
            int b = data[index++];
            int avg = (r + g + b) / 3;

            // Convert the average color to an ASCII character
            asciiArt[i * width + j] = asciiChars[avg / 32];
        }
    }

    // Print the ASCII art
    printf("%s\n", asciiArt);

    // Free the memory allocated for the ASCII art
    free(asciiArt);
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user specified an image file
    if (argc != 2) {
        printf("Usage: %s <image file>\n", argv[0]);
        return 1;
    }

    // Convert the image file to ASCII art
    imageToAscii(argv[1]);

    return 0;
}