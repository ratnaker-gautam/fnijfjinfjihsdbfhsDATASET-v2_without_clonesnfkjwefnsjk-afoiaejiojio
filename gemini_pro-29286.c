//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    unsigned char r, g, b;
} pixel;

pixel image[WIDTH][HEIGHT];

int main() {
    // Read the image from a file
    FILE *file = fopen("image.bmp", "rb");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Skip the header
    fseek(file, 54, SEEK_SET);

    // Read the image data
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fread(&image[i][j], sizeof(pixel), 1, file);
        }
    }

    // Close the file
    fclose(file);

    // Convert the image to ASCII art
    char art[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Calculate the brightness of the pixel
            double brightness = (0.2126 * image[i][j].r) + (0.7152 * image[i][j].g) + (0.0722 * image[i][j].b);

            // Convert the brightness to a character
            char c;
            if (brightness < 30) {
                c = '#';
            } else if (brightness < 60) {
                c = '&';
            } else if (brightness < 90) {
                c = 'o';
            } else {
                c = ' ';
            }

            // Store the character in the art array
            art[i][j] = c;
        }
    }

    // Print the ASCII art to the console
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", art[i][j]);
        }
        printf("\n");
    }

    return EXIT_SUCCESS;
}