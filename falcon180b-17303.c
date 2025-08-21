//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double real, double imag) {
    double z_real = 0.0;
    double z_imag = 0.0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && z_real * z_real + z_imag * z_imag < 4.0) {
        double temp_real = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2.0 * z_real * z_imag + imag;
        z_real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal(double x1, double y1, double x2, double y2) {
    double x_min = x1;
    double x_max = x2;
    double y_min = y1;
    double y_max = y2;

    double x_step = (x_max - x_min) / WIDTH;
    double y_step = (y_max - y_min) / HEIGHT;

    for (int x = 0; x < WIDTH; x++) {
        double real = x_min + x * x_step;
        for (int y = 0; y < HEIGHT; y++) {
            double imag = y_min + y * y_step;
            int value = mandelbrot(real, imag);

            if (value == MAX_ITERATIONS) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    generate_fractal(-2.0, -2.0, 1.0, 1.0);
    return 0;
}