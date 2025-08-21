//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 60

// ASCII characters from dark to light
const char* ascii_chars = "@%#*+=-:. ";
#define ASCII_CHARS_LENGTH (sizeof(ascii_chars)/sizeof(ascii_chars[0]) - 1)

// Struct to hold the pixel data
typedef struct {
    unsigned char r, g, b;   // RGB values
} Pixel;

// Function declarations
void convert_image_to_ascii(const char* filename);
void get_image_size(FILE* fp, int* width, int* height);
Pixel* read_image_data(FILE* fp, int width, int height);
void generate_ascii_art(Pixel* image, int width, int height);
float calculate_luminance(Pixel pixel);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Hark! Thou must provide the image file as an argument.\n");
        return 1;
    }

    convert_image_to_ascii(argv[1]);
    return 0;
}

void convert_image_to_ascii(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    
    if (!fp) {
        printf("Alas! File not found: %s\n", filename);
        return;
    }

    int width, height;
    get_image_size(fp, &width, &height);

    Pixel* image = read_image_data(fp, width, height);
    fclose(fp);

    if (image) {
        generate_ascii_art(image, width, height);
        free(image);
    }
}

void get_image_size(FILE* fp, int* width, int* height) {
    // Simulate reading an image size (for example purposes, manually set size)
    *width = WIDTH;
    *height = HEIGHT;
}

Pixel* read_image_data(FILE* fp, int width, int height) {
    // Allocate memory for the image
    Pixel* image = (Pixel*)malloc(sizeof(Pixel) * width * height);
    if (!image) {
        printf("Fie! Memory allocation failed.\n");
        return NULL;
    }

    // Simulate reading image data (using random colors for illustration)
    for (int i = 0; i < width * height; ++i) {
        image[i].r = rand() % 256; // Random red value
        image[i].g = rand() % 256; // Random green value
        image[i].b = rand() % 256; // Random blue value
    }

    return image;
}

void generate_ascii_art(Pixel* image, int width, int height) {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Pixel pixel = image[y * width + x];
            float luminance = calculate_luminance(pixel);
            int char_index = (int)(luminance / 255 * (ASCII_CHARS_LENGTH - 1));
            putchar(ascii_chars[char_index]);
        }
        putchar('\n');
    }
}

// Function to calculate luminance
float calculate_luminance(Pixel pixel) {
    return 0.299f * pixel.r + 0.587f * pixel.g + 0.114f * pixel.b;
}