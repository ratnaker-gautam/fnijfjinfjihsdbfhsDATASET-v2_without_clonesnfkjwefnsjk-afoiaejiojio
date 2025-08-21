//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <limits.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 500
#define COLOR_COUNT 256

// Function prototypes
void init(int seed);
int mandelbrot(double real, double imag);
void pixel_art(int x, int y, int color);

int main() {
    srand(time(NULL));
    init(rand());

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color = mandelbrot(x / WIDTH * 3.5 - 2.5, y / HEIGHT * 2 - 1);
            pixel_art(x, y, color);
        }
    }

    return 0;
}

void init(int seed) {
    srand(seed);
}

int mandelbrot(double real, double imag) {
    const double escape_time = 2.0;
    double zx = 0, zy = 0, temp;
    int iterations = 0;

    while (zx * zx + zy * zy <= escape_time * escape_time && iterations < MAX_ITERATIONS) {
        temp = zx * zx - zy * zy + real;
        zy = 2 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations % COLOR_COUNT;
}

void pixel_art(int x, int y, int color) {
    printf("\x1b[38;5;%dm ", color);
}