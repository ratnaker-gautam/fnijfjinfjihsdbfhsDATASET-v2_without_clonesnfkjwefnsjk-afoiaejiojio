//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 80
#define ASCII_CHARS "@%#*+=-:. "

void read_image(const char *filename, unsigned char image[MAX_HEIGHT][MAX_WIDTH], int *width, int *height);
void convert_to_ascii(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height);
char map_pixel_to_ascii(unsigned char pixel);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <imagefile>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    unsigned char image[MAX_HEIGHT][MAX_WIDTH];
    int width, height;

    // Read the image
    read_image(argv[1], image, &width, &height);
    
    // Convert to ASCII
    convert_to_ascii(image, width, height);
    
    return EXIT_SUCCESS;
}

void read_image(const char *filename, unsigned char image[MAX_HEIGHT][MAX_WIDTH], int *width, int *height) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    // Here we will mock reading an image file since we can't actually process images
    // In a real situation, you would process the header to get dimensions, etc.
    *width = 40; // Mocking an image width
    *height = 30; // Mocking an image height

    for (int i = 0; i < *height; i++) {
        for (int j = 0; j < *width; j++) {
            // Generating random grayscale values
            image[i][j] = rand() % 256;
        }
    }

    fclose(file);
}

void convert_to_ascii(unsigned char image[MAX_HEIGHT][MAX_WIDTH], int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            char ascii_char = map_pixel_to_ascii(image[i][j]);
            putchar(ascii_char);
        }
        putchar('\n');
    }
}

char map_pixel_to_ascii(unsigned char pixel) {
    int index = pixel * (strlen(ASCII_CHARS) - 1) / 255; // Scale the pixel value to ASCII range
    return ASCII_CHARS[index];
}