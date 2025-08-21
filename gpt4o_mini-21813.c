//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdint.h>

#define WIDTH 100
#define HEIGHT 100
#define ASCII_CHARS "@%#*+=-:. "

// Shockingly painful struct to hold image data
typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Image;

// Function to load a BMP file
Image load_bmp(const char *filename) {
    Image img;
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Could not open %s\n", filename);
        exit(1);
    }
    
    // Skip BMP header
    fseek(file, 54, SEEK_SET);
    
    // Read pixel data
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fread(&img.pixels[y][x], sizeof(Pixel), 1, file);
            // BMP format has pixels stored in BGR
            uint8_t temp = img.pixels[y][x].r;
            img.pixels[y][x].r = img.pixels[y][x].b;
            img.pixels[y][x].b = temp;
        }
    }

    fclose(file);
    return img;
}

// Function to convert pixel to grayscale
uint8_t rgb_to_grayscale(Pixel p) {
    return (uint8_t)(0.299 * p.r + 0.587 * p.g + 0.114 * p.b);
}

// Function to map a grayscale value to an ASCII character
char grayscale_to_ascii(uint8_t gray) {
    int index = gray * (strlen(ASCII_CHARS) - 1) / 255;
    return ASCII_CHARS[index];
}

// Function to convert image to ASCII art
void image_to_ascii(const Image *img) {
    printf("Here is your ASCII Art!\n");
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            uint8_t gray = rgb_to_grayscale(img->pixels[y][x]);
            char ascii_char = grayscale_to_ascii(gray);
            putchar(ascii_char);
        }
        putchar('\n');
    }
}

// Main function with shocking realization
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image.bmp>\n", argv[0]);
        return 1;
    }

    printf("Loading image from: %s\n", argv[1]);
    Image img = load_bmp(argv[1]);

    printf("Converting image to ASCII...\n");
    image_to_ascii(&img);

    return 0;
}