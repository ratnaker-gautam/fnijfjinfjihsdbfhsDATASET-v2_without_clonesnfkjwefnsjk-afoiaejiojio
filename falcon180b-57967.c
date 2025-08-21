//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define COLOR_MAP_SIZE 256

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    int x;
    int y;
} Pixel;

void fractal(double xmin, double xmax, double ymin, double ymax, int max_iter, double (*func)(double, double)) {
    int i, j;
    double dx = (xmax - xmin) / WIDTH;
    double dy = (ymax - ymin) / HEIGHT;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            double x = xmin + i * dx;
            double y = ymin + j * dy;
            int iter = mandelbrot(x, y, max_iter);

            if (iter == max_iter) {
                printf(".");
            } else {
                printf("%d", iter % 8);
            }
        }
        printf("\n");
    }
}

int mandelbrot(double x, double y, int max_iter) {
    double real = 0, imag = 0;
    int iter = 0;

    while (iter < max_iter && (real * real + imag * imag) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iter++;
    }

    return iter;
}

int main() {
    fractal(-2, 1, -1.5, 1.5, MAX_ITER, mandelbrot);
    return 0;
}