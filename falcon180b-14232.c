//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define MAX_ITER 1000
#define WIDTH 800
#define HEIGHT 600
#define BORDER 50
#define COLOR_COUNT 256

typedef struct {
    int x, y;
    int color;
} Point;

void init_fractal(int width, int height, Point *fractal) {
    int i, j;
    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            fractal[i * height + j].x = i;
            fractal[i * height + j].y = j;
            fractal[i * height + j].color = rand() % COLOR_COUNT;
        }
    }
}

int mandelbrot(int x, int y, int max_iter, Point *fractal) {
    double real = 0, imag = 0;
    int i;
    for (i = 0; i < max_iter; i++) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        if (real * real + imag * imag > 4) {
            return i;
        }
    }
    return max_iter;
}

void draw_fractal(int width, int height, Point *fractal, int max_iter) {
    int i, j;
    for (i = 0; i < width; i++) {
        for (j = 0; j < height; j++) {
            int iter = mandelbrot(i, j, max_iter, fractal);
            iter = iter % COLOR_COUNT;
            printf("\033[38;5;%dm ", iter);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Point fractal[WIDTH * HEIGHT];
    init_fractal(WIDTH, HEIGHT, fractal);
    draw_fractal(WIDTH, HEIGHT, fractal, MAX_ITER);
    return 0;
}