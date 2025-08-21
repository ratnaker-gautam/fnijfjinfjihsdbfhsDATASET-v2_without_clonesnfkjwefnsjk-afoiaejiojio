//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

typedef struct {
    int x;
    int y;
} Point;

void drawPixel(int x, int y, int color) {
    printf("%d,%d:%d\n", x, y, color);
}

int isInside(Point p) {
    int x = p.x;
    int y = p.y;
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

void mandelbrot(int x, int y) {
    double real = (double)x / WIDTH * 3.5 - 2.5;
    double imag = (double)y / HEIGHT * 2 - 1;
    int iter = 0;
    while (iter < MAX_ITER && pow(real, 2) + pow(imag, 2) < 4) {
        double tempReal = pow(real, 2) - pow(imag, 2) + (double)x / WIDTH * 3.5;
        imag = 2 * real * imag + (double)y / HEIGHT * 2;
        real = tempReal;
        iter++;
    }
    if (iter == MAX_ITER) {
        drawPixel(x, y, 0);
    } else {
        drawPixel(x, y, iter % 8 + 8);
    }
}

int main() {
    srand(time(NULL));
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mandelbrot(x, y);
        }
    }
    return 0;
}