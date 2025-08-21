//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define ESCAPE_TIME 4.0

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imag = 0;

    for (iterations = 0; iterations < MAX_ITERATIONS && fabs(real) + fabs(imag) < ESCAPE_TIME; iterations++) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
    }

    return iterations;
}

void generate_fractal(double x_min, double x_max, double y_min, double y_max) {
    FILE *fp;
    int row, col;
    double x, y;

    fp = fopen("mandelbrot.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (row = 0; row < HEIGHT; row++) {
        for (col = 0; col < WIDTH; col++) {
            x = (x_min + (x_max - x_min) * col / (WIDTH - 1));
            y = (y_min + (y_max - y_min) * row / (HEIGHT - 1));

            fprintf(fp, "%d %d %d ", mandelbrot(x, y), mandelbrot(x, y), mandelbrot(x, y));
        }
    }

    fclose(fp);
}

int main(int argc, char **argv) {
    double x_min, x_max, y_min, y_max;

    x_min = -2.0;
    x_max = 1.0;
    y_min = -1.5;
    y_max = 1.5;

    generate_fractal(x_min, x_max, y_min, y_max);

    return 0;
}