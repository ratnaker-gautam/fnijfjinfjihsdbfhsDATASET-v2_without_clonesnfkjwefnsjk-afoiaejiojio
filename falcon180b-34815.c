//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define WIDTH 800
#define HEIGHT 600
#define ZOOM 1.0

int mandelbrot(double real, double imag) {
    double zr = 0.0, zi = 0.0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (zr * zr + zi * zi) < 4.0) {
        double temp = zr * zr - zi * zi + real;
        zi = 2.0 * zr * zi + imag;
        zr = temp;
        iterations++;
    }

    return iterations;
}

void generate_fractal(double min_x, double max_x, double min_y, double max_y, FILE* output) {
    int x, y;
    double dx = (max_x - min_x) / WIDTH;
    double dy = (max_y - min_y) / HEIGHT;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            double real = min_x + x * dx;
            double imag = min_y + y * dy;

            int value = mandelbrot(real, imag);

            fprintf(output, "%d ", value);
        }
    }
}

int main() {
    FILE* output = fopen("fractal.txt", "w");

    if (output == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }

    generate_fractal(-2.0, 1.0, -1.5, 1.5, output);

    fclose(output);

    return 0;
}