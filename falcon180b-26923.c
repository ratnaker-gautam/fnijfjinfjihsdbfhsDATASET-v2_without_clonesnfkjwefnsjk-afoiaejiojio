//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 200
#define NUM_COLORS 256

typedef struct {
    int x, y;
    int color;
} Pixel;

void set_pixel(int x, int y, int color) {
    printf("\033[38;2;%d;%d;%dm ", color % 8 + 30, color / 8 % 6 + 40, color / 64);
    printf("\033[48;2;%d;%d;%dm ", color % 8 + 30, color / 8 % 6 + 40, color / 64);
    printf("\033[0m ");
}

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && real * real + imag * imag <= 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

int main() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_real = -2.0 + (double)x / WIDTH * 3.0;
            double c_imag = -1.5 + (double)y / HEIGHT * 2.0;

            int color = mandelbrot(c_real, c_imag) % NUM_COLORS;

            set_pixel(x, y, color);
        }
    }

    return 0;
}