//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int max_iterations = 100;
double zoom_level = 1.0;

void draw_pixel(int x, int y, int color) {
    printf("\033[48;2;%d;%d;%dm ", color, color, color);
    printf("\033[H");
}

int mandelbrot(double real, double imag) {
    double zr = 0.0;
    double zi = 0.0;
    int iterations = 0;

    while (iterations < max_iterations && (zr * zr + zi * zi) < 4.0) {
        double tmp = zr * zr - zi * zi + real;
        zi = 2.0 * zr * zi + imag;
        zr = tmp;
        iterations++;
    }

    return iterations;
}

int main() {
    int width = 1000;
    int height = 1000;
    int x, y;
    double x_min, x_max, y_min, y_max;
    double dx, dy;

    printf("\033[2J");

    x_min = -2.0;
    x_max = 1.0;
    y_min = -1.5;
    y_max = 1.5;

    dx = (x_max - x_min) / (double)width;
    dy = (y_max - y_min) / (double)height;

    for (y = 0; y < height; y++) {
        double y_real = y_min + dy * y;

        for (x = 0; x < width; x++) {
            double x_real = x_min + dx * x;
            int color = mandelbrot(x_real, y_real) % 8;

            draw_pixel(x, y, color);
        }
    }

    return 0;
}