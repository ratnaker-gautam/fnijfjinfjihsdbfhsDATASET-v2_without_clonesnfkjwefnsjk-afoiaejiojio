//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000
#define COLOR_MAP_SIZE 256

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

Color color_map[COLOR_MAP_SIZE];

void init_color_map() {
    for (int i = 0; i < COLOR_MAP_SIZE; i++) {
        color_map[i].r = (i * 5) % 256;
        color_map[i].g = (i * 3) % 256;
        color_map[i].b = (i * 2) % 256;
    }
}

int mandelbrot(double x, double y) {
    const double threshold = 4.0;
    int iterations = 0;
    double real = 0.0, imaginary = 0.0;

    while (iterations < MAX_ITERATIONS && real * real + imaginary * imaginary <= threshold) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2.0 * real * imaginary + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void render_fractal(int start_x, int start_y, int end_x, int end_y) {
    for (int y = start_y; y <= end_y; y++) {
        for (int x = start_x; x <= end_x; x++) {
            double c_real = (double)x / WIDTH * 3.0 - 2.0;
            double c_imaginary = (double)y / HEIGHT * 2.0 - 1.0;
            int iterations = mandelbrot(c_real, c_imaginary);
            Color color = color_map[iterations % COLOR_MAP_SIZE];

            printf("%c%c%c", color.r, color.g, color.b);
        }
        printf("\n");
    }
}

int main() {
    init_color_map();

    render_fractal(0, 0, WIDTH - 1, HEIGHT - 1);

    return 0;
}