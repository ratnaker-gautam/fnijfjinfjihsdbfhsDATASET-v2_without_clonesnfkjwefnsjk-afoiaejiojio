//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000
#define THRESHOLD 2.0

typedef struct {
    int x, y;
} Point;

void init() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            setPixel(i, j, 0);
        }
    }
}

void setPixel(int x, int y, int color) {
    printf("SetPixel(%d, %d, %d)\n", x, y, color);
}

int mandelbrot(double x, double y) {
    int iter = 0;
    double real = 0, imag = 0;
    while (iter < MAX_ITER && (real * real + imag * imag) < THRESHOLD) {
        double temp = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp;
        iter++;
    }
    return iter;
}

void generate() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            double x = (double)j / WIDTH * 3.0 - 2.0;
            double y = (double)i / HEIGHT * 2.0 - 1.0;
            int color = mandelbrot(x, y);
            setPixel(i, j, color);
        }
    }
}

int main() {
    init();
    generate();
    return 0;
}