//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 256

typedef struct {
    int x;
    int y;
    int r;
    int g;
    int b;
} Pixel;

Pixel *generatePixels() {
    Pixel *pixels = (Pixel *) malloc(WIDTH * HEIGHT * sizeof(Pixel));
    if (pixels == NULL) {
        printf("Memory error\n");
        exit(1);
    }
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i].x = i % WIDTH;
        pixels[i].y = i / WIDTH;
        pixels[i].r = rand() % MAX_COLOR;
        pixels[i].g = rand() % MAX_COLOR;
        pixels[i].b = rand() % MAX_COLOR;
    }
    return pixels;
}

void drawPixel(Pixel pixel, int x, int y) {
    printf("#%02X%02X%02X ", pixel.r, pixel.g, pixel.b);
}

void drawRow(Pixel *row, int width) {
    for (int i = 0; i < width; i++) {
        drawPixel(row[i], i, 0);
    }
    printf("\n");
}

void drawImage(Pixel *pixels, int width, int height) {
    for (int i = 0; i < height; i++) {
        drawRow(pixels + i * width, width);
    }
}

int main() {
    srand(time(NULL));
    Pixel *pixels = generatePixels();
    drawImage(pixels, WIDTH, HEIGHT);
    free(pixels);
    return 0;
}