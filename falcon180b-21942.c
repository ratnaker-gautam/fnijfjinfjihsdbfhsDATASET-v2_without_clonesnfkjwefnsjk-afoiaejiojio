//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 256

int mandelbrot(int x, int y) {
    double real = x / (double)WIDTH * 3.0 - 2.0;
    double imag = y / (double)HEIGHT * 2.0 - 1.0;
    int iterations = 0;
    double zx = 0, zy = 0;

    while (iterations < MAX_ITERATIONS && zx * zx + zy * zy < 4.0) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations % COLOR_COUNT;
}

void generate_fractal() {
    srand(time(NULL));

    FILE *fp = fopen("fractal.ppm", "wb");
    if (fp == NULL) {
        printf("Error creating file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, COLOR_COUNT - 1);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color = mandelbrot(x, y);
            fprintf(fp, "%d ", color);
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal();
    return 0;
}