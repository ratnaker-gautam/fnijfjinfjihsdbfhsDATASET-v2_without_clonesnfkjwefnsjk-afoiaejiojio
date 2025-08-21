//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define ZOOM_FACTOR 1.1
#define OFFSET_X -2.0
#define OFFSET_Y -1.5

typedef struct {
    int x;
    int y;
} Point;

void draw_pixel(int x, int y, int color) {
    int offset = y * WIDTH + x;
    printf("%c", color);
}

int is_in_mandelbrot_set(double real, double imag, int max_iterations) {
    int iterations = 0;
    double z_real = 0.0, z_imag = 0.0;

    while (iterations < max_iterations && abs(z_real) + abs(z_imag) < 2.0) {
        double temp_real = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2.0 * z_real * z_imag + imag;
        z_real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal(int max_iterations) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            double real = OFFSET_X + x * ZOOM_FACTOR;
            double imag = OFFSET_Y + y * ZOOM_FACTOR;
            int color = is_in_mandelbrot_set(real, imag, max_iterations);
            draw_pixel(x, y, color);
        }
    }
}

int main() {
    generate_fractal(MAX_ITERATIONS);
    return 0;
}