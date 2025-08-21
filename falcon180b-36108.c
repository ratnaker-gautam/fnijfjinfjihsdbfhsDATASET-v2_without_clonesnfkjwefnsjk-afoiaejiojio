//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000
#define ESCAPE_TIME 4.0

int mandelbrot(int x, int y) {
    double real = x / WIDTH * 3.0 - 2.0;
    double imag = y / HEIGHT * 2.0 - 1.0;

    int iterations = 0;
    double zx = 0.0, zy = 0.0;

    while (iterations < MAX_ITERATIONS && zx * zx + zy * zy < ESCAPE_TIME) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations;
}

void surreal_fractal() {
    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: Could not create file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = HEIGHT - 1; y >= 0; y--) {
        for (int x = 0; x < WIDTH; x++) {
            int value = mandelbrot(x, y);

            double hue = (double)value / MAX_ITERATIONS;

            int r = (int)(255.0 * hue);
            int g = (int)(255.0 * (1.0 - hue));
            int b = (int)(255.0 * (1.0 - hue));

            fprintf(fp, "%c%c%c", r, g, b);
        }
    }

    fclose(fp);
}

int main() {
    surreal_fractal();
    return 0;
}