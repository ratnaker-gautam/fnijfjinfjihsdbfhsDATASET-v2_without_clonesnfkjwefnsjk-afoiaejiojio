//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define COLOR_MAX 255

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

Color mandelbrot(int x, int y) {
    int iter = 0;
    double real = x / WIDTH * 3.0 - 2.0;
    double imag = y / HEIGHT * 2.0 - 1.0;
    double real_sq = real * real;
    double imag_sq = imag * imag;
    while (iter < MAX_ITER && real_sq + imag_sq < 4.0) {
        double new_real = real_sq - imag_sq + x / WIDTH * 3.0 - 2.0;
        double new_imag = 2.0 * real * imag + y / HEIGHT * 2.0 - 1.0;
        real = new_real;
        imag = new_imag;
        real_sq = real * real;
        imag_sq = imag * imag;
        ++iter;
    }
    if (iter == MAX_ITER) {
        return (Color){0, 0, 0};
    } else {
        return (Color){iter % COLOR_MAX, iter % COLOR_MAX, iter % COLOR_MAX};
    }
}

void draw_fractal(void) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            Color c = mandelbrot(x, y);
            printf("%c%c%c", c.r, c.g, c.b);
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    draw_fractal();
    return 0;
}