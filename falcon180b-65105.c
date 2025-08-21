//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

typedef struct {
    int x, y;
} Point;

void init() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            setpixel(i, j, 0);
        }
    }
}

void setpixel(int x, int y, int color) {
    //TODO: Implement setpixel function
}

int mandelbrot(double real, double imag, int iter) {
    if (iter == MAX_ITER) {
        return 0;
    } else if (pow(real, 2) + pow(imag, 2) > 4) {
        return iter;
    } else {
        return mandelbrot(real*real - imag*imag + 0.1, 2*real*imag + 0.1, iter+1);
    }
}

void generate_fractal() {
    int i, j;
    double xmin, xmax, ymin, ymax;
    double dx, dy;
    for (i = 0; i < WIDTH; i++) {
        xmin = -2.0 + i * 3.0 / (WIDTH - 1);
        xmax = 1.0 + i * 3.0 / (WIDTH - 1);
        for (j = 0; j < HEIGHT; j++) {
            ymin = -1.5 + j * 3.0 / (HEIGHT - 1);
            ymax = 1.5 + j * 3.0 / (HEIGHT - 1);
            dx = (xmax - xmin) / WIDTH;
            dy = (ymax - ymin) / HEIGHT;
            for (int k = 0; k < MAX_ITER; k++) {
                double real = xmin + i * dx;
                double imag = ymin + j * dy;
                int color = mandelbrot(real, imag, k);
                setpixel(i, j, color);
            }
        }
    }
}

int main() {
    init();
    generate_fractal();
    return 0;
}