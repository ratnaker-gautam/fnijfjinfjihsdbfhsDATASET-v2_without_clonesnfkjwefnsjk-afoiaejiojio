//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define WIDTH 800
#define HEIGHT 600
#define X_MIN -2.0
#define X_MAX 1.0
#define Y_MIN -1.5
#define Y_MAX 1.5

// Function to calculate the Mandelbrot set
int mandelbrot(double x, double y) {
    double real = 0.0, imag = 0.0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && cabs(real + imag) <= 2.0) {
        double temp = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp;
        iterations++;
    }

    if (iterations == MAX_ITERATIONS) {
        return 0;
    } else {
        return iterations;
    }
}

// Function to generate the fractal image
void generate_fractal(double x_min, double x_max, double y_min, double y_max, int width, int height, FILE *fp) {
    int i, j;
    double x, y, x_step, y_step;

    x_step = (x_max - x_min) / (double)width;
    y_step = (y_max - y_min) / (double)height;

    for (i = 0; i < height; i++) {
        y = y_min + i * y_step;

        for (j = 0; j < width; j++) {
            x = x_min + j * x_step;

            int value = mandelbrot(x, y);

            if (value == 0) {
                fprintf(fp, "%c", '.');
            } else {
                fprintf(fp, "%c", '#');
            }
        }

        fprintf(fp, "\n");
    }
}

int main() {
    FILE *fp;
    fp = fopen("mandelbrot.txt", "w");

    generate_fractal(X_MIN, X_MAX, Y_MIN, Y_MAX, WIDTH, HEIGHT, fp);

    fclose(fp);

    return 0;
}