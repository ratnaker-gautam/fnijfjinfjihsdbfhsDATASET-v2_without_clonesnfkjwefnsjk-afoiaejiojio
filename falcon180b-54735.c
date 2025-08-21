//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 256

typedef struct {
    int x, y;
    int r, g, b;
} Pixel;

void init_pixels(Pixel pixels[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            pixels[i][j].r = rand() % COLOR_COUNT;
            pixels[i][j].g = rand() % COLOR_COUNT;
            pixels[i][j].b = rand() % COLOR_COUNT;
        }
    }
}

void mandelbrot(int x, int y, int max_iterations, Pixel* pixel) {
    double real = (double)x / WIDTH;
    double imag = (double)y / HEIGHT;
    double zx = 0, zy = 0;
    int iterations = 0;

    while (iterations < max_iterations && zx * zx + zy * zy < 4) {
        double temp = zx * zx - zy * zy + real;
        zy = 2 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    double color = (double)iterations / max_iterations;
    pixel->r = (int)(255 * color);
    pixel->g = (int)(255 * color);
    pixel->b = (int)(255 * color);
}

int main() {
    srand(time(NULL));

    Pixel pixels[WIDTH][HEIGHT];
    init_pixels(pixels);

    FILE* output = fopen("mandelbrot.ppm", "wb");

    fprintf(output, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, COLOR_COUNT - 1);

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            mandelbrot(i, j, MAX_ITERATIONS, &pixels[i][j]);
        }
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            fprintf(output, "%d %d %d ", pixels[i][j].r, pixels[i][j].g, pixels[i][j].b);
        }
    }

    fclose(output);

    return 0;
}