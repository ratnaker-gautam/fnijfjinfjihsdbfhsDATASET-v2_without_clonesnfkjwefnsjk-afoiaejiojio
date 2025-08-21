//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

typedef struct {
    int x, y;
} Point;

void draw_point(int x, int y, int color) {
    printf("%c%d;%d;%d", 0x1B, 0x5B, y, x);
}

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imaginary = 0;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = temp_real;

        if (real * real + imaginary * imaginary > 4) {
            break;
        }

        iterations++;
    }

    return iterations;
}

void generate_fractal(int x, int y, int width, int height, int max_iterations) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            double x_pos = (double)j / width * 3.5 - 2.5;
            double y_pos = (double)i / height * 2 - 1;

            int color = mandelbrot(x_pos, y_pos) % max_iterations;

            draw_point(j, i, color);
        }
    }
}

int main() {
    int max_iterations = 8;
    generate_fractal(0, 0, WIDTH, HEIGHT, max_iterations);

    return 0;
}