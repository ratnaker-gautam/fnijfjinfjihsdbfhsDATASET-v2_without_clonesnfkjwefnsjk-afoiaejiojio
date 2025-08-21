//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 50
#define MAX_CHAR 256

typedef struct {
    uint8_t r, g, b;
} Pixel;

Pixel image[HEIGHT][WIDTH];

void load_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(1);
    }

    // Skip header (assumes a simple BMP format)
    fseek(file, 54, SEEK_SET);
    
    // Reading pixel data
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            uint8_t b, g, r; // BMP format is BGR
            fread(&b, sizeof(uint8_t), 1, file);
            fread(&g, sizeof(uint8_t), 1, file);
            fread(&r, sizeof(uint8_t), 1, file);
            image[y][x] = (Pixel){r, g, b};
        }
    }

    fclose(file);
}

char map_pixel_to_ascii(Pixel pixel) {
    // Convert color to grayscale
    uint8_t gray = (uint8_t)(0.299 * pixel.r + 0.587 * pixel.g + 0.114 * pixel.b);
    
    // Map the grayscale value to ASCII characters
    const char *ascii_chars = "@%#*+=-:. "; // Characters from darkest to lightest
    int index = gray * (strlen(ascii_chars) - 1) / 255; // Normalizing to the range [0, strlen(ascii_chars)-1]

    return ascii_chars[index];
}

void convert_image_to_ascii() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            char ascii_char = map_pixel_to_ascii(image[y][x]);
            printf("%c", ascii_char);
        }
        printf("\n"); // New line at the end of each image row
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    load_image(argv[1]);
    convert_image_to_ascii();

    return 0;
}