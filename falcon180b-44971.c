//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define MIN_X -2.0
#define MAX_X 1.0
#define MIN_Y -1.5
#define MAX_Y 1.5
#define WIDTH 800
#define HEIGHT 600
#define COLOR_MAX 255

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0.0;
    double imaginary = 0.0;

    while (iterations < MAX_ITERATIONS && real * real + imaginary * imaginary < 4.0) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2.0 * real * imaginary + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal(FILE* output) {
    double x_min = MIN_X;
    double x_max = MAX_X;
    double y_min = MIN_Y;
    double y_max = MAX_Y;
    double x_step = (x_max - x_min) / WIDTH;
    double y_step = (y_max - y_min) / HEIGHT;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_real = x_min + x * x_step;
            double c_imaginary = y_min + y * y_step;
            int iterations = mandelbrot(c_real, c_imaginary);
            int color_index = iterations * COLOR_MAX / MAX_ITERATIONS;

            fprintf(output, "%c%c%c", (char)(color_index >> 16), (char)(color_index >> 8), (char)color_index);
        }
    }
}

int main() {
    char* filename = "mandelbrot.ppm";
    FILE* output = fopen(filename, "wb");

    if (output == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    fprintf(output, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, COLOR_MAX);
    generate_fractal(output);

    fclose(output);
    printf("Fractal generated successfully!\n");

    return 0;
}