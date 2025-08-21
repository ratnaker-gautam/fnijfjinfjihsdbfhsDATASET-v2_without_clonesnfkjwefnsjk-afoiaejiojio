//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

void draw_fractal(int x, int y, int iterations) {
    if (iterations == MAX_ITERATIONS) {
        printf(".");
        return;
    }
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    if (iterations == 0) {
        printf("*");
    } else {
        printf(" ");
    }
}

void generate_fractal() {
    int x, y, iterations;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            iterations = 0;
            while (iterations < MAX_ITERATIONS) {
                double c_real = x / WIDTH * 3.0 - 2.0;
                double c_imag = y / HEIGHT * 2.0 - 1.0;
                double z_real = 0.0;
                double z_imag = 0.0;
                while (z_real * z_real + z_imag * z_imag < 4.0 && iterations < MAX_ITERATIONS) {
                    double z_real_new = z_real * z_real - z_imag * z_imag + c_real;
                    double z_imag_new = 2.0 * z_real * z_imag + c_imag;
                    z_real = z_real_new;
                    z_imag = z_imag_new;
                    iterations++;
                }
                if (iterations == MAX_ITERATIONS) {
                    draw_fractal(x, y, iterations);
                }
            }
        }
    }
}

int main() {
    printf("Generating fractal...\n");
    generate_fractal();
    printf("Done.\n");
    return 0;
}