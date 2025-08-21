//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define X_MIN -2.0
#define X_MAX 1.0
#define Y_MIN -1.5
#define Y_MAX 1.5
#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 255

typedef struct {
    int x;
    int y;
} Point;

void draw_pixel(int x, int y, int color) {
    printf("#%03X", color);
}

int mandelbrot(double x, double y) {
    double real = 0.0;
    double imag = 0.0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (real * real + imag * imag) < 4.0) {
        double new_real = real * real - imag * imag + x;
        double new_imag = 2.0 * real * imag + y;

        real = new_real;
        imag = new_imag;
        iterations++;
    }

    return iterations % MAX_COLOR;
}

void generate_fractal(int width, int height) {
    double x_scale = (X_MAX - X_MIN) / width;
    double y_scale = (Y_MAX - Y_MIN) / height;

    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            double x_value = X_MIN + x * x_scale;
            double y_value = Y_MAX - y * y_scale;

            int color = mandelbrot(x_value, y_value);
            draw_pixel(x, y, color);
        }
    }
}

int main() {
    generate_fractal(WIDTH, HEIGHT);

    return 0;
}