//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <ctype.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ITER 256

typedef complex double complex_t;

void draw_pixel(int x, int y) {
    printf("\033[%d;%dH%c", y, x, '*');
}

int mandelbrot(complex_t z, int max_iter) {
    complex_t z_prev;
    int iter;

    for (iter = 0; iter < max_iter; ++iter) {
        z_prev = z;
        z = z * z;
        z = z + I * 0.15;

        if (abs(z) > 2.0)
            break;
    }

    return iter;
}

int main() {
    int x, y, iter;
    complex_t z;

    puts("\033[H");
    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            z = (complex_t){x * 0.0125 - 0.75, y * 0.005};
            iter = mandelbrot(z, MAX_ITER);
            putchar(iter > MAX_ITER / 2 ? '#' : ' ');

            if ((x + y) % 20 == 0)
                usleep(50000);
        }
        puts("\033[~25J");
    }

    return 0;
}