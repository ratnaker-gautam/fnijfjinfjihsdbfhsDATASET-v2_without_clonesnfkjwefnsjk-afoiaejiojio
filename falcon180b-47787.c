//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_MAP_SIZE 256

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int r;
    int g;
    int b;
} Color;

Color color_map[COLOR_MAP_SIZE];

void init_color_map() {
    int i;
    for (i = 0; i < COLOR_MAP_SIZE; i++) {
        color_map[i].r = i * 8;
        color_map[i].g = i * 8;
        color_map[i].b = i * 8;
    }
}

int mandelbrot(double x, double y) {
    double real = 0;
    double imag = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && real * real + imag * imag < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal() {
    int i, j;
    double x_min, x_max, y_min, y_max;
    double dx, dy;

    x_min = -2.0;
    x_max = 1.0;
    y_min = -1.5;
    y_max = 1.5;

    dx = (x_max - x_min) / WIDTH;
    dy = (y_max - y_min) / HEIGHT;

    for (i = 0; i < WIDTH; i++) {
        double x = x_min + i * dx;

        for (j = 0; j < HEIGHT; j++) {
            double y = y_min + j * dy;

            int iterations = mandelbrot(x, y);
            Color color = color_map[iterations % COLOR_MAP_SIZE];

            printf("%d ", color.r);
            printf("%d ", color.g);
            printf("%d ", color.b);
        }
    }
}

int main() {
    init_color_map();
    generate_fractal();

    return 0;
}