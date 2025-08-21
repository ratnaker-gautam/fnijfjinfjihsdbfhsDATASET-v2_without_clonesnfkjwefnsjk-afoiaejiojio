//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 100
#define X_MIN -2.0
#define X_MAX 1.0
#define Y_MIN -1.5
#define Y_MAX 1.5
#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 255

int mandelbrot(double x, double y) {
    double real = 0.0;
    double imag = 0.0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && abs(real) + abs(imag) < 2.0) {
        double temp_real = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal() {
    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR);

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            double x = (X_MIN + (X_MAX - X_MIN) * j / (WIDTH - 1)) * (HEIGHT - i) / (HEIGHT - 1) + X_MIN;
            double y = (Y_MIN + (Y_MAX - Y_MIN) * i / (HEIGHT - 1)) * (WIDTH - j) / (WIDTH - 1) + Y_MIN;

            int color = mandelbrot(x, y) % MAX_COLOR;

            fprintf(fp, "%d ", color);
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal();

    return 0;
}