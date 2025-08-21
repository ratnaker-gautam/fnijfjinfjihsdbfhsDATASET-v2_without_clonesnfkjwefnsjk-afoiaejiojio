//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0, imag = 0;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;

        if (real * real + imag * imag > 4) {
            break;
        }

        iterations++;
    }

    return iterations;
}

void draw_mandelbrot(int x1, int y1, int x2, int y2) {
    for (int x = x1; x < x2; x++) {
        for (int y = y1; y < y2; y++) {
            int iterations = mandelbrot(x, y);
            int color = iterations % 8 * 32;

            printf("\033[38;5;%dm ", color);
        }
    }
}

int main() {
    int x1 = -2, y1 = -1.5, x2 = 1, y2 = 1.5;
    int x, y;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            x = j * (x2 - x1) / WIDTH + x1;
            y = i * (y2 - y1) / HEIGHT + y1;

            draw_mandelbrot(x - 3, y - 3, x + 3, y + 3);
        }
    }

    return 0;
}