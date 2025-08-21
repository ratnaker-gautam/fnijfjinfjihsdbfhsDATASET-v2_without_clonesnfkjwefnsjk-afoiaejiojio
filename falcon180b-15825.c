//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

// Function to calculate the Mandelbrot set
int mandelbrot(double x, double y) {
    double real = 0;
    double imaginary = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && abs(real) + abs(imaginary) < 2.0) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2.0 * real * imaginary + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

// Function to generate the fractal image
void generate_fractal(int width, int height) {
    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", width, height, 255);

    double x_min = -2.0;
    double x_max = 1.0;
    double y_min = -1.5;
    double y_max = 1.5;

    double x_step = (x_max - x_min) / width;
    double y_step = (y_max - y_min) / height;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double c_real = x_min + x * x_step;
            double c_imaginary = y_min + y * y_step;
            int value = mandelbrot(c_real, c_imaginary);

            if (value == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0\n");
            } else {
                double hue = (double)value / MAX_ITERATIONS;
                fprintf(fp, "%d %d %d\n", (int)(255 * hue), (int)(255 * hue), (int)(255 * hue));
            }
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal(WIDTH, HEIGHT);
    printf("Fractal generated successfully!\n");
    return 0;
}