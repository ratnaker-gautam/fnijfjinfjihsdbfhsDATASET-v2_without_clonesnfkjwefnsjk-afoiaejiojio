//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imaginary = 0;

    for (int i = 0; i < MAX_ITERATIONS; ++i) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = temp_real;

        if (real * real + imaginary * imaginary > 4) {
            return iterations;
        }

        ++iterations;
    }

    return iterations;
}

void generate_fractal() {
    FILE *output = fopen("fractal.ppm", "wb");

    if (output == NULL) {
        printf("Error: Could not create output file.\n");
        exit(1);
    }

    fprintf(output, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_ITERATIONS);

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            double real = (double)x / WIDTH * 3 - 2;
            double imaginary = (double)y / HEIGHT * 2 - 1;

            int value = mandelbrot(real, imaginary);

            if (value == MAX_ITERATIONS) {
                fprintf(output, "0 0 0\n");
            } else {
                int r = value % 8;
                int g = (value / 8) % 8;
                int b = (value / 64) % 8;

                fprintf(output, "%d %d %d\n", r, g, b);
            }
        }
    }

    fclose(output);
}

int main() {
    generate_fractal();

    return 0;
}