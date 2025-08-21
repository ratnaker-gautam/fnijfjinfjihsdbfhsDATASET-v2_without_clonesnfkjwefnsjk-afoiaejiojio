//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0, imag = 0;

    for (int i = 0; i < MAX_ITERATIONS; ++i) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;

        if (real * real + imag * imag > 4) {
            break;
        }

        ++iterations;
    }

    return iterations;
}

void generate_fractal(int *pixels) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int iterations = mandelbrot(x, y);

            if (iterations == MAX_ITERATIONS) {
                pixels[y * WIDTH + x] = 0;
            } else {
                int color = iterations % 8 * 32;
                pixels[y * WIDTH + x] = color;
            }
        }
    }
}

int main() {
    int *pixels = malloc(WIDTH * HEIGHT * sizeof(int));

    generate_fractal(pixels);

    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            printf("%d ", pixels[y * WIDTH + x]);
        }
        printf("\n");
    }

    free(pixels);

    return 0;
}