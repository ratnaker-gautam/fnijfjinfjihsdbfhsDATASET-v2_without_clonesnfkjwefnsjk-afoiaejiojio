//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_MAP_SIZE 256

int color_map[COLOR_MAP_SIZE];

void init_color_map() {
    int i;
    for (i = 0; i < COLOR_MAP_SIZE; i++) {
        color_map[i] = i * 8;
    }
}

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = (double)x / WIDTH * 3.5 - 2.5;
    double imag = (double)y / HEIGHT * 2.0 - 1.0;

    double real_part = 0;
    double imag_part = 0;

    while (iterations < MAX_ITERATIONS && (real_part * real_part + imag_part * imag_part) < 4.0) {
        double temp_real = real_part * real_part - imag_part * imag_part + real;
        imag_part = 2.0 * real_part * imag_part + imag;
        real_part = temp_real;
        iterations++;
    }

    return iterations % COLOR_MAP_SIZE;
}

void render_fractal() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int value = mandelbrot(x, y);
            printf("%d ", value);
        }
        printf("\n");
    }
}

int main() {
    init_color_map();
    render_fractal();

    return 0;
}