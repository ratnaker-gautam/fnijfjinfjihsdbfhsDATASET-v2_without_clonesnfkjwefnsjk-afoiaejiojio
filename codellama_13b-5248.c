//Code Llama-13B DATASET v1.0 Category: Image to ASCII art converter ; Style: expert-level
/*
 * C Image to ASCII Art Converter
 *
 * Usage: ./image_to_ascii <image_file>
 *
 * Description:
 * This program converts an image file to ASCII art.
 * The output is a text-based representation of the image.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define WIDTH 80
#define HEIGHT 25

// Function prototypes
void print_usage(void);
void convert_image(char *image_file);

// Global variables
char ascii_art[HEIGHT][WIDTH];

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return 1;
    }

    convert_image(argv[1]);

    return 0;
}

void print_usage(void) {
    printf("Usage: ./image_to_ascii <image_file>\n");
}

void convert_image(char *image_file) {
    // Load the image
    FILE *fp = fopen(image_file, "rb");
    if (!fp) {
        printf("Error: Unable to open image file.\n");
        return;
    }

    // Read the image data
    uint8_t image_data[WIDTH * HEIGHT * 3];
    fread(image_data, sizeof(uint8_t), WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    // Convert the image data to ASCII art
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int index = (i * WIDTH + j) * 3;
            int r = image_data[index];
            int g = image_data[index + 1];
            int b = image_data[index + 2];

            int average = (r + g + b) / 3;

            if (average < 128) {
                ascii_art[i][j] = ' ';
            } else {
                ascii_art[i][j] = '@';
            }
        }
    }

    // Print the ASCII art
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", ascii_art[i][j]);
        }
        printf("\n");
    }
}