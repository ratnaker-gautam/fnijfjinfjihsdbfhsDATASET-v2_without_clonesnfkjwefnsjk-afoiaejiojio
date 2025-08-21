//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#define WIDTH 80
#define HEIGHT 25
#define MAX_ITERATIONS 255

typedef struct {
    int x;
    int y;
} Point;

void draw_pixel(int x, int y) {
    if (x > 0 && x <= WIDTH && y > 0 && y <= HEIGHT) {
        printf("%c", x >= WIDTH / 2 ? '#' : '.');
        if (x == WIDTH / 2 && y == HEIGHT / 2)
            printf("O");
        fflush(stdout);
    }
}

int mandelbrot(double real, double imag) {
    complex z = 0;
    complex c = (complex){real, imag};
    int iterations = 0;

    while (abs(z) <= 2 && iterations < MAX_ITERATIONS) {
        z = z * z + c;
        iterations++;
    }

    return iterations;
}

int main() {
    double x_min = -2.0;
    double x_max = 1.0;
    double y_min = -1.5;
    double y_max = 1.5;

    int grid_x, grid_y;

    for (grid_y = 0; grid_y < HEIGHT; grid_y++) {
        for (grid_x = 0; grid_x < WIDTH; grid_x++) {
            double real = x_min + (x_max - x_min) * ((double)grid_x / (WIDTH - 1));
            double imag = y_min + (y_max - y_min) * ((double)grid_y / (HEIGHT - 1));

            int iterations = mandelbrot(real, imag);

            if (iterations > MAX_ITERATIONS / 2) {
                draw_pixel(grid_x, grid_y);
                continue;
            }

            for (int i = 0; i < iterations; i++) {
                draw_pixel(grid_x, grid_y);
            }
        }
        printf("\n");
    }

    return 0;
}