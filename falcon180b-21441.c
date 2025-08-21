//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITER 100
#define MAX_WIDTH 800
#define MAX_HEIGHT 800

int mandelbrot(double x, double y) {
    int iter = 0;
    double zx = 0, zy = 0;

    while (iter < MAX_ITER && (zx * zx + zy * zy) < 4) {
        double tmp = zx * zx - zy * zy + x;
        zy = 2 * zx * zy + y;
        zx = tmp;
        iter++;
    }

    return iter;
}

void draw_mandelbrot(double x1, double y1, double x2, double y2, int width, int height) {
    double dx = (x2 - x1) / width;
    double dy = (y2 - y1) / height;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            double cx = x1 + j * dx;
            double cy = y1 + i * dy;

            int iter = mandelbrot(cx, cy);

            if (iter == MAX_ITER) {
                printf(" ");
            } else {
                int color = iter % 8;
                printf("%c", "01234567"[color]);
            }
        }
        printf("\n");
    }
}

int main() {
    double x1 = -2.0, y1 = -1.5, x2 = 1.0, y2 = 1.5;
    int width = MAX_WIDTH, height = MAX_HEIGHT;

    draw_mandelbrot(x1, y1, x2, y2, width, height);

    return 0;
}