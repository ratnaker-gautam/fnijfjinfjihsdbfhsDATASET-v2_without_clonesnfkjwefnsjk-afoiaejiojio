//Gemma-7B DATASET v1.0 Category: Image Editor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PIXELS 1024

typedef struct Pixel {
    int r, g, b, a;
} Pixel;

Pixel pixels[MAX_PIXELS];

void draw_pixel(int x, int y, int r, int g, int b) {
    pixels[x + MAX_PIXELS * y].r = r;
    pixels[x + MAX_PIXELS * y].g = g;
    pixels[x + MAX_PIXELS * y].b = b;
    pixels[x + MAX_PIXELS * y].a = 255;
}

int main() {
    int i, j, x, y;

    // Initialize pixels
    for (i = 0; i < MAX_PIXELS; i++) {
        pixels[i].r = 0;
        pixels[i].g = 0;
        pixels[i].b = 0;
        pixels[i].a = 0;
    }

    // Draw a line
    for (x = 0; x < MAX_PIXELS; x++) {
        draw_pixel(x, 0, 255, 0, 0);
    }

    // Draw a circle
    for (x = -50; x <= 50; x++) {
        for (y = -50; y <= 50; y++) {
            if (x * x + y * y <= 2500) {
                draw_pixel(x + 50, y + 50, 0, 255, 0);
            }
        }
    }

    // Display pixels
    for (i = 0; i < MAX_PIXELS; i++) {
        printf("%d, %d, %d, %d ", pixels[i].r, pixels[i].g, pixels[i].b, pixels[i].a);
    }

    return 0;
}