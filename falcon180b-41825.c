//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0;
    double imaginary = 0;

    for (int i = 0; i < MAX_ITERATIONS; ++i) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = temp_real;

        if (real * real + imaginary * imaginary > 4) {
            break;
        }

        ++iterations;
    }

    return iterations;
}

void generate_fractal(int x, int y, int width, int height, int max_iterations) {
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            double x_min = -2.0 + (double)j / (double)width * 3.0;
            double x_max = 1.0 + (double)j / (double)width * 3.0;
            double y_min = -1.5 + (double)i / (double)height * 2.0;
            double y_max = 1.5 + (double)i / (double)height * 2.0;

            int iterations = mandelbrot(x_min, y_min) + mandelbrot(x_max, y_min) +
                              mandelbrot(x_min, y_max) + mandelbrot(x_max, y_max);

            if (iterations == max_iterations) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    generate_fractal(0, 0, WIDTH, HEIGHT, MAX_ITERATIONS);

    return 0;
}