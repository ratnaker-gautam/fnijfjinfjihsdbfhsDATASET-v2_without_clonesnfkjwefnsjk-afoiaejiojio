//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_PIXELS 10000
#define MAX_COLORS 256

typedef struct {
    int x;
    int y;
    int color;
} Pixel;

Pixel pixels[MAX_PIXELS];
int num_pixels = 0;
int palette[MAX_COLORS];

void generate_palette() {
    for (int i = 0; i < MAX_COLORS; i++) {
        int r = rand() % 256;
        int g = rand() % 256;
        int b = rand() % 256;
        palette[i] = (r << 16) | (g << 8) | b;
    }
}

void generate_pixel() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    int color = rand() % MAX_COLORS;
    pixels[num_pixels++] = (Pixel) {x, y, color};
}

void generate_art() {
    srand(time(NULL));
    generate_palette();
    for (int i = 0; i < num_pixels; i++) {
        Pixel pixel = pixels[i];
        int color = palette[pixel.color];
        int r = color >> 16 & 0xFF;
        int g = color >> 8 & 0xFF;
        int b = color & 0xFF;
        fprintf(stdout, "pixel %d %d %d %d\n", pixel.x, pixel.y, r, g, b);
    }
}

int main() {
    generate_art();
    return 0;
}