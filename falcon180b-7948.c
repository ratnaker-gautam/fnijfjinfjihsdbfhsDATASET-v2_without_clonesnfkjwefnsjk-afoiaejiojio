//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot_escape_time(double x, double y, int max_iterations) {
    double real = 0, imag = 0;
    int iterations = 0;

    while (iterations < max_iterations && (real * real + imag * imag) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

int main() {
    srand(time(NULL));

    double x_min = -2.0, x_max = 1.0;
    double y_min = -1.5, y_max = 1.5;

    int width = WIDTH, height = HEIGHT;
    int max_iterations = MAX_ITERATIONS;

    double delta_x = (x_max - x_min) / width;
    double delta_y = (y_max - y_min) / height;

    FILE *fp = fopen("mandelbrot.ppm", "wb");

    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n%d\n", width, height, 255);

    for (int y = 0; y < height; y++) {
        double y_value = y_min + y * delta_y;

        for (int x = 0; x < width; x++) {
            double x_value = x_min + x * delta_x;

            int iterations = mandelbrot_escape_time(x_value, y_value, max_iterations);

            double color_scale = (double)iterations / max_iterations;

            fprintf(fp, "%c%c%c", (int)(255 * color_scale), (int)(255 * color_scale), (int)(255 * color_scale));
        }
    }

    fclose(fp);

    printf("Mandelbrot fractal saved as mandelbrot.ppm.\n");

    return 0;
}