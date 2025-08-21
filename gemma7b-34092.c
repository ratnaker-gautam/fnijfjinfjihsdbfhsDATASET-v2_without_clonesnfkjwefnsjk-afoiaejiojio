//Gemma-7B DATASET v1.0 Category: Image Editor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

#define RED 0
#define GREEN 1
#define BLUE 2

typedef struct Pixel {
    int r, g, b;
} Pixel;

Pixel pixels[MAX_WIDTH * MAX_HEIGHT];

void draw_pixel(int x, int y, int r, int g, int b) {
    pixels[x * MAX_HEIGHT + y].r = r;
    pixels[x * MAX_HEIGHT + y].g = g;
    pixels[x * MAX_HEIGHT + y].b = b;
}

void save_image(char *filename) {
    FILE *fp = fopen(filename, "wb");
    fwrite(pixels, sizeof(Pixel) * MAX_WIDTH * MAX_HEIGHT, 1, fp);
    fclose(fp);
}

int main() {
    int x, y, r, g, b;

    // Initialize pixels
    for (x = 0; x < MAX_WIDTH; x++) {
        for (y = 0; y < MAX_HEIGHT; y++) {
            pixels[x * MAX_HEIGHT + y].r = 0;
            pixels[x * MAX_HEIGHT + y].g = 0;
            pixels[x * MAX_HEIGHT + y].b = 0;
        }
    }

    // Draw pixels
    draw_pixel(100, 50, 255, 0, 0);
    draw_pixel(200, 100, 0, 255, 0);
    draw_pixel(300, 150, 0, 0, 255);

    // Save image
    save_image("image.bmp");

    return 0;
}