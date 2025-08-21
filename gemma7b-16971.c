//Gemma-7B DATASET v1.0 Category: Pixel Art Generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 16
#define HEIGHT 16

typedef struct Pixel {
    int r;
    int g;
    int b;
} Pixel;

Pixel pixels[WIDTH * HEIGHT];

void generate_pixel_art() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixels[x + WIDTH * y].r = rand() % 256;
            pixels[x + WIDTH * y].g = rand() % 256;
            pixels[x + WIDTH * y].b = rand() % 256;
        }
    }
}

int main() {
    generate_pixel_art();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", pixels[x + WIDTH * y].r);
        }
        printf("\n");
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", pixels[x + WIDTH * y].g);
        }
        printf("\n");
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", pixels[x + WIDTH * y].b);
        }
        printf("\n");
    }

    return 0;
}