//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 100
#define COLOR_SCHEME 1

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0, imag = 0;
    double temp_real, temp_imag;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        temp_real = real * real - imag * imag + x;
        temp_imag = 2 * real * imag + y;
        real = temp_real;
        imag = temp_imag;

        if (real * real + imag * imag > 4) {
            return iterations;
        }

        iterations++;
    }

    return iterations;
}

void draw_fractal(int x, int y, int width, int height, int max_iterations, int color_scheme) {
    int iterations;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            iterations = mandelbrot(j, i);
            if (color_scheme == 1) {
                printf("%c", 219 - (iterations % 8));
            } else if (color_scheme == 2) {
                printf("%c", 196 + (iterations % 16));
            } else if (color_scheme == 3) {
                printf("%c", 226 + (iterations % 32));
            }
        }
        printf("\n");
    }
}

int main() {
    draw_fractal(0, 0, WIDTH, HEIGHT, MAX_ITERATIONS, COLOR_SCHEME);
    return 0;
}