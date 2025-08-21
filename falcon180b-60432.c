//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define COLOR_MAX 255

typedef struct {
    int x, y;
} Point;

void draw_pixel(int x, int y, int color) {
    printf("%d,%d:%d\n", x, y, color);
}

int mandelbrot(double x, double y) {
    double real = 0.0, imag = 0.0;
    int iter = 0;

    while (iter < MAX_ITER && abs(real*real + imag*imag) < 4.0) {
        double temp_real = real*real - imag*imag + x;
        imag = 2.0*real*imag + y;
        real = temp_real;
        iter++;
    }

    if (iter == MAX_ITER)
        return COLOR_MAX;
    else
        return iter % COLOR_MAX;
}

void generate_fractal() {
    double x_min = -2.0, x_max = 1.0;
    double y_min = -1.5, y_max = 1.5;
    double x_scale = (WIDTH - 1) / (x_max - x_min);
    double y_scale = (HEIGHT - 1) / (y_max - y_min);

    for (int x = 0; x < WIDTH; x++) {
        double real = x_min + x * x_scale;
        for (int y = 0; y < HEIGHT; y++) {
            double imag = y_min + y * y_scale;
            int color = mandelbrot(real, imag);
            draw_pixel(x, y, color);
        }
    }
}

int main() {
    generate_fractal();
    return 0;
}