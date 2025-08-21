//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define MAX_ITER 1000
#define PI 3.14159265358979323846
#define COLORS 8
#define WIDTH 800
#define HEIGHT 800
#define BORDER 50

void draw_pixel(int x, int y, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        printf("%d ", color);
    }
}

void mandelbrot(double real, double imag, int max_iter, int *iter) {
    complex double z = {real, imag};
    complex double c = {-0.8, 0.156};

    for (int i = 0; i < max_iter; i++) {
        z = pow(z, 2) + c;
        if (cabs(z) > 2.0) {
            *iter = i;
            return;
        }
    }

    *iter = max_iter;
}

int main() {
    int iter;
    double x_min, x_max, y_min, y_max;
    double dx, dy;
    int color;

    x_min = -2.0;
    x_max = 1.0;
    y_min = -1.5;
    y_max = 1.5;

    dx = (x_max - x_min) / (WIDTH - 2 * BORDER);
    dy = (y_max - y_min) / (HEIGHT - 2 * BORDER);

    for (int y = 0; y < HEIGHT; y++) {
        double y_real = y_min + (y - BORDER) * dy;

        for (int x = 0; x < WIDTH; x++) {
            double x_real = x_min + (x - BORDER) * dx;

            int i;
            for (i = 0; i < COLORS; i++) {
                mandelbrot(x_real, y_real, MAX_ITER, &iter);

                if (iter == MAX_ITER) {
                    break;
                }
            }

            color = i % COLORS;
            draw_pixel(x, y, color);
        }
    }

    return 0;
}