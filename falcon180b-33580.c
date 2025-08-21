//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define MAX_COLORS 256

typedef struct pixel {
    int x, y;
    unsigned char r, g, b;
} Pixel;

Pixel *generate_pixels(int width, int height) {
    Pixel *pixels = malloc(sizeof(Pixel) * width * height);
    if (pixels == NULL) {
        printf("Error: Failed to allocate memory\n");
        exit(EXIT_FAILURE);
    }

    srand(time(NULL));
    int colors[MAX_COLORS] = {0};

    for (int i = 0; i < MAX_COLORS; i++) {
        colors[i] = rand() % 256;
    }

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int color_index = rand() % MAX_COLORS;
            pixels[y * width + x].r = colors[color_index];
            pixels[y * width + x].g = colors[color_index];
            pixels[y * width + x].b = colors[color_index];
        }
    }

    return pixels;
}

void print_pixels(Pixel *pixels, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            printf("%02X%02X%02X ", pixels[y * width + x].r, pixels[y * width + x].g, pixels[y * width + x].b);
        }
        printf("\n");
    }
}

int main() {
    Pixel *pixels = generate_pixels(WIDTH, HEIGHT);
    print_pixels(pixels, WIDTH, HEIGHT);

    free(pixels);
    return 0;
}