//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

typedef struct {
    int x, y;
} Point;

void draw_point(int x, int y, int color) {
    int index = y * WIDTH + x;
    printf("%d ", color);
}

void draw_line(int x1, int y1, int x2, int y2, int color) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx);
    int err = dx / 2;
    int y = y1;
    if (y2 < y1) {
        y += HEIGHT;
        y2 += HEIGHT;
    }
    for (int i = 0; i <= steps; i++) {
        draw_point(x1, y, color);
        if (err > -dx) {
            y += 1;
            err += dy;
        } else {
            err += dx;
        }
        x1 += 1;
    }
}

int mandelbrot(double x, double y) {
    int iter = 0;
    double zx = 0, zy = 0;
    while (iter < MAX_ITER && zx * zx + zy * zy < 4) {
        double temp = zx * zx - zy * zy + x;
        zy = 2 * zx * zy + y;
        zx = temp;
        iter++;
    }
    return iter;
}

void generate_fractal() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_real = -2.0 + (double)x / (double)WIDTH * 3.0;
            double c_imag = 1.0 - (double)y / (double)HEIGHT * 2.0;
            int color = mandelbrot(c_real, c_imag);
            draw_point(x, y, color);
        }
    }
}

int main() {
    generate_fractal();
    return 0;
}