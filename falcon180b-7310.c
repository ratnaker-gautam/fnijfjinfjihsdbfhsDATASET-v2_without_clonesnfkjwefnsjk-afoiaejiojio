//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THRESHOLD 4.0

typedef struct {
    double real;
    double imag;
} Complex;

void mandelbrot(double x, double y, int max_iterations, double threshold, int *iterations) {
    Complex z = {0, 0};
    Complex c = {x, y};
    for (int i = 0; i < max_iterations; i++) {
        Complex temp = {pow(c.real, 2) - pow(c.imag, 2) + c.real, 2 * c.real * c.imag + c.imag};
        c = temp;
        if (pow(c.real, 2) + pow(c.imag, 2) > threshold) {
            *iterations = i;
            break;
        }
    }
}

void generate_fractal(int width, int height, int max_iterations, double threshold) {
    FILE *fp = fopen("fractal.pbm", "wb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", width, height, 255);

    double x_min = -2.0, x_max = 1.0;
    double y_min = -1.5, y_max = 1.5;

    for (int x = 0; x < width; x++) {
        double x_value = x_min + (x_max - x_min) * x / (width - 1);
        for (int y = 0; y < height; y++) {
            double y_value = y_min + (y_max - y_min) * y / (height - 1);
            int iterations = 0;
            mandelbrot(x_value, y_value, max_iterations, threshold, &iterations);
            double color_value = iterations / (double) max_iterations;
            fprintf(fp, "%c", (int) (color_value * 255));
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal(WIDTH, HEIGHT, MAX_ITERATIONS, THRESHOLD);
    printf("Fractal generated successfully!\n");
    return 0;
}