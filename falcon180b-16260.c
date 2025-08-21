//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    double real = (double)x / WIDTH * 3.0 - 2.0;
    double imaginary = (double)y / HEIGHT * 2.0 - 1.0;
    int iterations = 0;
    double real_squared = real*real;
    double imaginary_squared = imaginary*imaginary;
    while (real_squared + imaginary_squared <= 4.0 && iterations < MAX_ITERATIONS) {
        double temp_real = real_squared - imaginary_squared + real;
        imaginary = 2.0 * real * imaginary + imaginary_squared;
        real = temp_real;
        real_squared = real*real;
        imaginary_squared = imaginary*imaginary;
        iterations++;
    }
    if (iterations == MAX_ITERATIONS) {
        return 0;
    } else {
        return iterations;
    }
}

void generate_fractal() {
    FILE *fp = fopen("fractal.ppm", "wb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int value = mandelbrot(x, y);
            if (value == 0) {
                fprintf(fp, "0 0 0 ");
            } else {
                int red = value % 8 * 32;
                int green = (value / 8) % 8 * 32;
                int blue = (value / 64) % 8 * 32;
                fprintf(fp, "%d %d %d ", red, green, blue);
            }
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal();
    return 0;
}