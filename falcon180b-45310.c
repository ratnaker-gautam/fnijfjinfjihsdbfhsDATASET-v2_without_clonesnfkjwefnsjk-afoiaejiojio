//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define MAX_X 800
#define MAX_Y 600

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0;
    double imaginary = 0;

    for (int i = 0; i < MAX_ITERATIONS; ++i) {
        double tempReal = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = tempReal;

        if (real * real + imaginary * imaginary > 4) {
            return iterations;
        }

        ++iterations;
    }

    return iterations;
}

int main() {
    FILE *fp = fopen("mandelbrot.ppm", "wb");

    if (fp == NULL) {
        printf("Error: could not create file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", MAX_X, MAX_Y, MAX_ITERATIONS);

    for (int y = MAX_Y - 1; y >= 0; --y) {
        for (int x = 0; x < MAX_X; ++x) {
            int value = mandelbrot(x / (double)MAX_X * 3 - 2, y / (double)MAX_Y * 2 - 1);

            if (value == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0 ");
            } else {
                int r = value % 8;
                int g = (value / 8) % 8;
                int b = (value / 64) % 8;

                fprintf(fp, "%d %d %d ", r, g, b);
            }
        }
    }

    fclose(fp);

    return 0;
}