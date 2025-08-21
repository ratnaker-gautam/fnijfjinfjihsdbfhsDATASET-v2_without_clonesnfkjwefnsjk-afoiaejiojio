//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 8

typedef struct {
    int r, g, b;
} Color;

Color colors[COLOR_COUNT] = {
    {0, 0, 0},
    {255, 0, 0},
    {0, 255, 0},
    {0, 0, 255},
    {255, 255, 0},
    {255, 0, 255},
    {0, 255, 255},
    {255, 255, 255}
};

void draw_pixel(int x, int y, Color color) {
    int index = (y * WIDTH + x) * 3;
    putchar(color.r);
    putchar(color.g);
    putchar(color.b);
}

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0, imag = 0;
    double last_real, last_imag;

    for (iterations = 0; iterations < MAX_ITERATIONS; iterations++) {
        last_real = real;
        last_imag = imag;

        real = real * real - imag * imag + x;
        imag = 2 * last_real * imag + y;

        if (real * real + imag * imag > 4) {
            return iterations;
        }
    }

    return MAX_ITERATIONS;
}

int main() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color_index = rand() % COLOR_COUNT;
            Color color = colors[color_index];
            int iterations = mandelbrot(x, y);

            if (iterations == MAX_ITERATIONS) {
                color = (Color) {0, 0, 0};
            }

            draw_pixel(x, y, color);
        }
    }

    return 0;
}