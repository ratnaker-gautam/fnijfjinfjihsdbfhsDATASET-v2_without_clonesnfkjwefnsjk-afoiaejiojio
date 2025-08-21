//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_RED 0xFF0000
#define COLOR_GREEN 0x00FF00
#define COLOR_BLUE 0x0000FF

int main(void) {
    unsigned int *pixels = (unsigned int *)malloc(WIDTH * HEIGHT * sizeof(unsigned int));
    int x, y, iterations;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            iterations = mandelbrot(x, y, MAX_ITERATIONS);
            if (iterations == MAX_ITERATIONS) {
                pixels[(y * WIDTH) + x] = COLOR_BLUE;
            } else {
                int r = (iterations % 8) * 32;
                int g = (iterations % 16) * 16;
                int b = (iterations % 32) * 8;
                pixels[(y * WIDTH) + x] = (r << 16) | (g << 8) | b;
            }
        }
    }

    FILE *fp = fopen("fractal.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not create file.\n");
        exit(1);
    }

    fwrite(pixels, sizeof(unsigned int), WIDTH * HEIGHT, fp);
    fclose(fp);

    system("fractal.bmp");

    free(pixels);
    return 0;
}

int mandelbrot(int x, int y, int max_iterations) {
    double real = x / 400.0;
    double imag = y / 300.0;
    double zx = 0.0;
    double zy = 0.0;
    int iterations = 0;

    while (zx * zx + zy * zy <= 4.0 && iterations < max_iterations) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations;
}