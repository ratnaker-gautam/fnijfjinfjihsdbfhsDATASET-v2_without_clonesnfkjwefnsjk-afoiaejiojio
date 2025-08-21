//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double real, double imag) {
    double zr = 0, zi = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (zr * zr + zi * zi) < 4) {
        double temp_r = zr * zr - zi * zi + real;
        double temp_i = 2 * zr * zi + imag;
        zr = temp_r;
        zi = temp_i;
        iterations++;
    }

    return iterations;
}

void generate_fractal() {
    double xmin, xmax, ymin, ymax;
    double dx, dy;
    int x, y;

    xmin = -2;
    xmax = 1;
    ymin = -1.5;
    ymax = 1.5;

    dx = (xmax - xmin) / WIDTH;
    dy = (ymax - ymin) / HEIGHT;

    for (y = 0; y < HEIGHT; y++) {
        double yc = ymin + (y * dy);
        for (x = 0; x < WIDTH; x++) {
            double xc = xmin + (x * dx);
            int value = mandelbrot(xc, yc);

            if (value == MAX_ITERATIONS) {
                printf(" ");
            } else {
                printf("%d ", value);
            }
        }
        printf("\n");
    }
}

int main() {
    generate_fractal();
    return 0;
}