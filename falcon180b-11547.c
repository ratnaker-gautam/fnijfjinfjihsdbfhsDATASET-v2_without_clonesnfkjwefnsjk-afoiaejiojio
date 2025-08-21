//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_MAP_SIZE 1024

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

void draw_pixel(int x, int y, Color color) {
    int index = (y * WIDTH + x) * 3;
    printf("%c%c%c", color.r, color.g, color.b);
}

Color get_color(int iterations, int max_iterations) {
    int index = iterations * (COLOR_MAP_SIZE / max_iterations);
    return (Color){index % 8, (index / 8) % 8, (index / 64) % 8};
}

int mandelbrot(double x, double y) {
    double real = 0, imaginary = 0;
    int iterations = 0;
    while (iterations < MAX_ITERATIONS && pow(real, 2) + pow(imaginary, 2) < 4) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = temp_real;
        iterations++;
    }
    return iterations;
}

void generate_fractal() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (double)x / WIDTH * 3 - 2;
            double imaginary = (double)y / HEIGHT * 2 - 1;
            int iterations = mandelbrot(real, imaginary);
            Color color = get_color(iterations, MAX_ITERATIONS);
            draw_pixel(x, y, color);
        }
    }
}

int main() {
    generate_fractal();
    return 0;
}