//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 600
#define HEIGHT 400
#define MAX_ITER 1000

typedef struct {
    int x, y;
} Point;

void draw_fractal(int x, int y, int iter) {
    if (iter == MAX_ITER) {
        printf("*");
    } else {
        printf(" ");
    }
}

int is_in_mandelbrot_set(double real, double imag, int iter) {
    double zr = 0, zi = 0, tr, ti;
    for (int i = 0; i < iter; i++) {
        tr = zr * zr - zi * zi + real;
        ti = 2 * zr * zi + imag;
        zr = tr;
        zi = ti;
        if (zr * zr + zi * zi > 4) {
            return 0;
        }
    }
    return 1;
}

void generate_fractal(int x, int y, int width, int height, int max_iter) {
    double xmin, xmax, ymin, ymax;
    xmin = -2.0;
    xmax = 1.0;
    ymin = -1.5;
    ymax = 1.5;

    double x_scale = (xmax - xmin) / width;
    double y_scale = (ymax - ymin) / height;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            double real = xmin + j * x_scale;
            double imag = ymin + i * y_scale;

            int iter = 0;
            while (is_in_mandelbrot_set(real, imag, iter) && iter < max_iter) {
                iter++;
            }

            draw_fractal(j, i, iter);
        }
    }
}

int main() {
    generate_fractal(0, 0, WIDTH, HEIGHT, MAX_ITER);
    return 0;
}