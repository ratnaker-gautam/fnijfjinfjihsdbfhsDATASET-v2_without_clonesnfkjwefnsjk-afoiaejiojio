//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 1000

void initialize_buffer(char buffer[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            buffer[y][x] = ' ';
        }
    }
}

void draw_mandelbrot(char buffer[HEIGHT][WIDTH]) {
    for (int x = 0; x < WIDTH; ++x) {
        for (int y = 0; y < HEIGHT; ++y) {
            double real = (x - WIDTH / 2) * 4.0 / WIDTH;
            double imag = (y - HEIGHT / 2) * 4.0 / HEIGHT;
            double z_real = 0, z_imag = 0;
            int iteration;

            for (iteration = 0; iteration < MAX_ITER; ++iteration) {
                double z_real2 = z_real * z_real;
                double z_imag2 = z_imag * z_imag;

                if (z_real2 + z_imag2 > 4.0) break;

                z_imag = 2 * z_real * z_imag + imag;
                z_real = z_real2 - z_imag2 + real;
            }

            if (iteration < MAX_ITER) {
                buffer[y][x] = ' ';
                if (iteration < MAX_ITER / 10) buffer[y][x] = '.';
                else if (iteration < MAX_ITER / 5) buffer[y][x] = '*';
                else if (iteration < MAX_ITER / 2) buffer[y][x] = 'o';
                else buffer[y][x] = '#';
            }
        }
    }
}

void print_buffer(char buffer[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            putchar(buffer[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    char buffer[HEIGHT][WIDTH];
    initialize_buffer(buffer);
    draw_mandelbrot(buffer);
    print_buffer(buffer);
    return 0;
}