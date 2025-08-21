//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 1000
#define MAX_ITER 1000
#define COLOR_MAX 255

int mandelbrot(double x, double y) {
    int iter = 0;
    double real = 0, imag = 0;

    while (iter < MAX_ITER && (real * real + imag * imag) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        ++iter;
    }

    return iter % COLOR_MAX;
}

int main() {
    srand(time(NULL));

    FILE *fp = fopen("mandelbrot.ppm", "wb");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open output file.\n");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, COLOR_MAX);

    double xmin = -2, xmax = 1, ymin = -1.5, ymax = 1.5;
    double xscale = (xmax - xmin) / WIDTH;
    double yscale = (ymax - ymin) / HEIGHT;

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            double c_real = xmin + x * xscale;
            double c_imag = ymin + y * yscale;

            int color = mandelbrot(c_real, c_imag);
            fprintf(fp, "%d ", color);
        }
    }

    fclose(fp);

    return 0;
}