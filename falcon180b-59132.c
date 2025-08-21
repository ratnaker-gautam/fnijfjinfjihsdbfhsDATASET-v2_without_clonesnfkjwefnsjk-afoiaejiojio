//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: happy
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

int get_color(int iterations) {
    return color_map[iterations % COLOR_MAP_SIZE];
}

void draw_pixel(int x, int y, int color) {
    printf("%c%c%c", color >> 16 & 0xFF, color >> 8 & 0xFF, color & 0xFF);
}

int mandelbrot(double x, double y) {
    double real = 0, imaginary = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && real * real + imaginary * imaginary <= 4) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

int main() {
    int i, j;
    double x, y;

    init_color_map();

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            x = (double)j / WIDTH * 3.5 - 2.5;
            y = (double)i / HEIGHT * 2 - 1;

            int color = get_color(mandelbrot(x, y));
            draw_pixel(color, color, color);
        }
    }

    return 0;
}