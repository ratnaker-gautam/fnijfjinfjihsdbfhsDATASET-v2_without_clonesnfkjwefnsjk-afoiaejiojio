//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000

typedef struct {
    double x;
    double y;
} Point;

void set_pixel(int x, int y, int color) {
    printf("#%06X\n", color);
}

int mandelbrot(double x, double y, int max_iterations) {
    double real = 0;
    double imag = 0;
    int iterations = 0;

    while (iterations < max_iterations && real * real + imag * imag <= 4) {
        double real_next = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = real_next;
        iterations++;
    }

    return iterations;
}

void generate_fractal(int x1, int y1, int x2, int y2) {
    int dx = (x2 - x1) / WIDTH;
    int dy = (y2 - y1) / HEIGHT;

    for (int x = x1; x <= x2; x += dx) {
        for (int y = y1; y <= y2; y += dy) {
            int color = mandelbrot(x, y, MAX_ITERATIONS) % 8 + 1;
            set_pixel(x, y, color);
        }
    }
}

int main() {
    srand(time(NULL));

    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    generate_fractal(-2, -2, 1, 1);

    return 0;
}