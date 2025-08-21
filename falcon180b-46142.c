//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480
#define MAX_PIXELS (WIDTH * HEIGHT)

typedef struct {
    int r, g, b;
} Pixel;

Pixel *pixels;

void init() {
    pixels = (Pixel *)malloc(MAX_PIXELS * sizeof(Pixel));
    if (pixels == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }
    memset(pixels, 0, MAX_PIXELS * sizeof(Pixel));
}

void set_pixel(int x, int y, int r, int g, int b) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        int index = y * WIDTH + x;
        pixels[index].r = r;
        pixels[index].g = g;
        pixels[index].b = b;
    }
}

void generate_art() {
    int x, y, r, g, b;
    srand(time(NULL));
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            r = rand() % 256;
            g = rand() % 256;
            b = rand() % 256;
            set_pixel(x, y, r, g, b);
        }
    }
}

void save_to_file(char *filename) {
    FILE *fp;
    fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: File open failed.\n");
        exit(1);
    }
    fwrite(pixels, sizeof(Pixel), MAX_PIXELS, fp);
    fclose(fp);
}

int main() {
    init();
    generate_art();
    save_to_file("art.raw");
    return 0;
}