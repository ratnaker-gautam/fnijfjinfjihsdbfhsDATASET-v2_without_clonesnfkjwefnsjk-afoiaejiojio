//GPT-4o-mini DATASET v1.0 Category: Image to ASCII art converter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

char grayscale_map[] = "@%#*+=-:. ";  // The ASCII characters to represent brightness from dark to light

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[MAX_HEIGHT][MAX_WIDTH];
    int width;
    int height;
} Image;

void load_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Unable to open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    fseek(file, 18, SEEK_SET); // Move to width/height
    fread(&img->width, sizeof(int), 1, file);
    fread(&img->height, sizeof(int), 1, file);
    fseek(file, 54, SEEK_SET); // Move to pixel data

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            fread(&img->pixels[y][x], sizeof(Pixel), 1, file);
        }
    }

    fclose(file);
}

int get_brightness(Pixel p) {
    return (int)(0.299 * p.r + 0.587 * p.g + 0.114 * p.b); // Luminance formula
}

void print_ascii_image(const Image *img) {
    for (int y = 0; y < img->height; y += img->height / MAX_HEIGHT) {
        for (int x = 0; x < img->width; x += img->width / MAX_WIDTH) {
            int brightness = get_brightness(img->pixels[y][x]);
            int index = (brightness * (strlen(grayscale_map) - 1)) / 255; // Normalize
            putchar(grayscale_map[index]);
        }
        putchar('\n');
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <image.bmp>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Image img;
    load_image(argv[1], &img);
    
    if (img.width > MAX_WIDTH || img.height > MAX_HEIGHT) {
        fprintf(stderr, "Image dimensions exceed maximum allowed size.\n");
        return EXIT_FAILURE;
    }

    print_ascii_image(&img);
    return EXIT_SUCCESS;
}