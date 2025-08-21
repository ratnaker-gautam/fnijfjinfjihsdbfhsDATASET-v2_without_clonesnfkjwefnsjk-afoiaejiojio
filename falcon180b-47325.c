//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

typedef struct {
    double x, y;
} Point;

void draw_pixel(int x, int y, int r, int g, int b) {
    int index = y * WIDTH + x;
    printf("set pixel %d,%d to (%d,%d,%d)\n", x, y, r, g, b);
}

int mandelbrot(double real, double imag, int iter) {
    double x = 0, y = 0;
    for (int i = 0; i < iter; i++) {
        double temp = x*x - y*y + real;
        y = 2*x*y + imag;
        x = temp;
        if (x*x + y*y > 4.0) {
            return i;
        }
    }
    return iter;
}

void generate_fractal(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            int iter = mandelbrot(i - WIDTH/2, j - HEIGHT/2, MAX_ITER);
            if (iter == MAX_ITER) {
                draw_pixel(i, j, 0, 0, 0);
            } else {
                int r = iter % 8 * 32;
                int g = iter % 16 * 16;
                int b = iter % 32 * 8;
                draw_pixel(i, j, r, g, b);
            }
        }
    }
}

int main() {
    generate_fractal(0, 0, WIDTH, HEIGHT);
    return 0;
}