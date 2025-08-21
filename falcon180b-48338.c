//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (real * real + imag * imag) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal(FILE *fp) {
    double x_min, x_max, y_min, y_max;
    double dx, dy;

    x_min = -2.0;
    x_max = 1.0;
    y_min = -1.5;
    y_max = 1.5;

    dx = (x_max - x_min) / WIDTH;
    dy = (y_max - y_min) / HEIGHT;

    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            double c_real = x_min + x * dx;
            double c_imag = y_min + y * dy;

            int value = mandelbrot(c_real, c_imag);

            fprintf(fp, "%d ", value);
        }
        fprintf(fp, "\n");
    }
}

int main(int argc, char *argv[]) {
    FILE *fp = fopen("mandelbrot.txt", "w");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    generate_fractal(fp);

    fclose(fp);

    return 0;
}