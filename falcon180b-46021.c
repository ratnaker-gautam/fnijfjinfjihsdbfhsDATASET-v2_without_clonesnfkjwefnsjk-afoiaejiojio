//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double real, double imag) {
    int iterations = 0;
    double z_real = 0, z_imag = 0;

    while (iterations < MAX_ITERATIONS && z_real * z_real + z_imag * z_imag < 4) {
        double tmp_real = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2 * z_real * z_imag + imag;
        z_real = tmp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal(double x_min, double x_max, double y_min, double y_max) {
    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    double x_scale = (x_max - x_min) / WIDTH;
    double y_scale = (y_max - y_min) / HEIGHT;

    for (int x = 0; x < WIDTH; x++) {
        double real = x_min + x * x_scale;
        for (int y = 0; y < HEIGHT; y++) {
            double imag = y_min + y * y_scale;
            int value = mandelbrot(real, imag);
            double color_scale = value / MAX_ITERATIONS;

            fprintf(fp, "%c%c%c", (int) (255 * color_scale), (int) (255 * color_scale), (int) (255 * color_scale));
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    generate_fractal(-2.0, 1.0, -1.5, 1.5);

    return 0;
}