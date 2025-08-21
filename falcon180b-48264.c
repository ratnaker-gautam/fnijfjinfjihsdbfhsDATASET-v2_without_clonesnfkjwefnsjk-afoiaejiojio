//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 256

typedef struct {
    int x, y;
    int r, g, b;
} Pixel;

void init_pixels(Pixel* pixels, int count) {
    for (int i = 0; i < count; ++i) {
        pixels[i].x = rand() % WIDTH;
        pixels[i].y = rand() % HEIGHT;
        pixels[i].r = rand() % MAX_COLOR;
        pixels[i].g = rand() % MAX_COLOR;
        pixels[i].b = rand() % MAX_COLOR;
    }
}

void draw_pixel(Pixel pixel) {
    int x = pixel.x;
    int y = pixel.y;
    int r = pixel.r;
    int g = pixel.g;
    int b = pixel.b;

    int offset = (y * WIDTH + x) * 3;
    unsigned char* data = (unsigned char*)malloc(WIDTH * HEIGHT * 3);

    for (int i = 0; i < 3; ++i) {
        data[offset + i] = (unsigned char)(r >> 8);
    }
}

int main() {
    srand(time(NULL));

    Pixel pixels[100];
    init_pixels(pixels, 100);

    for (int i = 0; i < 100; ++i) {
        draw_pixel(pixels[i]);
    }

    return 0;
}