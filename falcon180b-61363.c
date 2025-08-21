//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imag = 0;

    for (int i = 0; i < MAX_ITERATIONS; ++i) {
        real = real*real - imag*imag + x;
        imag = 2*real*imag + y;

        if (real*real + imag*imag > 4) {
            break;
        }

        ++iterations;
    }

    return iterations;
}

void draw_fractal(int x, int y, int width, int height, int max_iterations) {
    double xmin = -2.0, xmax = 1.0;
    double ymin = -1.5, ymax = 1.5;

    double xscale = (xmax - xmin) / width;
    double yscale = (ymax - ymin) / height;

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            double xc = xmin + j * xscale;
            double yc = ymin + i * yscale;

            int value = mandelbrot(xc, yc) % max_iterations;

            if (value == max_iterations) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    draw_fractal(0, 0, WIDTH, HEIGHT, MAX_ITERATIONS);

    return 0;
}