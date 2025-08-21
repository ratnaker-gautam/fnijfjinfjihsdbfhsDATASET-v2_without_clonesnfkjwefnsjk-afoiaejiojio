//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 100

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0.0;
    double imaginary = 0.0;

    for (int i = 0; i < MAX_ITERATIONS; ++i) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = temp_real;

        if (real * real + imaginary * imaginary > 4.0) {
            break;
        }

        ++iterations;
    }

    return iterations;
}

void generate_fractal(int x, int y, int width, int height, int max_iterations) {
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            int value = mandelbrot(x + j, y + i) % max_iterations;

            if (value == max_iterations) {
                printf("  ");
            } else if (value > 0) {
                printf("%d ", value);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int x = -2.0;
    int y = -1.5;

    generate_fractal(x, y, WIDTH, HEIGHT, MAX_ITERATIONS);

    return 0;
}