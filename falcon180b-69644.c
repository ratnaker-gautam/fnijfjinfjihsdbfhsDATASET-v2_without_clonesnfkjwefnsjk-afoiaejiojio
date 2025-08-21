//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_ITER 1000
#define WIDTH 800
#define HEIGHT 600
#define X_MIN -2.0
#define X_MAX 1.0
#define Y_MIN -1.5
#define Y_MAX 1.5
#define COLOR_MAP_SIZE 256

int mandelbrot(double x, double y) {
    int iter = 0;
    double real = 0, imag = 0;

    while (iter < MAX_ITER && (real * real + imag * imag) <= 4.0) {
        double temp_real = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp_real;
        ++iter;
    }

    return iter;
}

void generate_fractal(double x_min, double x_max, double y_min, double y_max) {
    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, COLOR_MAP_SIZE);

    double delta_x = (x_max - x_min) / WIDTH;
    double delta_y = (y_max - y_min) / HEIGHT;

    for (int x = 0; x < WIDTH; ++x) {
        double real = x_min + x * delta_x;

        for (int y = 0; y < HEIGHT; ++y) {
            double imag = y_min + y * delta_y;

            int color = mandelbrot(real, imag) % COLOR_MAP_SIZE;

            fprintf(fp, "%c%c%c ", (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    generate_fractal(X_MIN, X_MAX, Y_MIN, Y_MAX);

    printf("Fractal generated successfully.\n");

    return 0;
}