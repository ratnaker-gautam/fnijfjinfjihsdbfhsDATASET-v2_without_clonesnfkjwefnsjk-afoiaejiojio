//Gemma-7B DATASET v1.0 Category: Pixel Art Generator ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 16
#define HEIGHT 16

typedef struct Pixel {
    int r, g, b;
} Pixel;

Pixel pixels[WIDTH * HEIGHT];

void generate_pixel_art() {
    pixels[0].r = 255;
    pixels[0].g = 0;
    pixels[0].b = 0;

    pixels[1].r = 0;
    pixels[1].g = 255;
    pixels[1].b = 0;

    pixels[2].r = 0;
    pixels[2].g = 0;
    pixels[2].b = 255;

    pixels[3].r = 255;
    pixels[3].g = 255;
    pixels[3].b = 0;

    pixels[4].r = 0;
    pixels[4].g = 0;
    pixels[4].b = 255;

    pixels[5].r = 255;
    pixels[5].g = 255;
    pixels[5].b = 255;
}

int main() {
    generate_pixel_art();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", pixels[x + WIDTH * y].r);
            printf("%c", pixels[x + WIDTH * y].g);
            printf("%c", pixels[x + WIDTH * y].b);
            printf(" ");
        }
        printf("\n");
    }

    return 0;
}