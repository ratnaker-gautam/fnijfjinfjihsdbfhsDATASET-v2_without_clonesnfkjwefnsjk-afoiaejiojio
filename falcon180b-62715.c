//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double real, double imag) {
    double zr = 0, zi = 0;
    int iterations = 0;

    for (iterations = 0; iterations < MAX_ITERATIONS && (zr * zr + zi * zi) <= 4; iterations++) {
        double temp = zr * zr - zi * zi + real;
        zi = 2 * zr * zi + imag;
        zr = temp;
    }

    return iterations;
}

void draw_mandelbrot(double min_real, double max_real, double min_imag, double max_imag) {
    int x, y;
    double real, imag;
    FILE *output = fopen("mandelbrot.ppm", "wb");

    fprintf(output, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            real = min_real + (max_real - min_real) * x / WIDTH;
            imag = min_imag + (max_imag - min_imag) * y / HEIGHT;

            fprintf(output, "%d %d %d ", mandelbrot(real, imag), mandelbrot(real, imag), mandelbrot(real, imag));
        }
    }

    fclose(output);
}

int main(int argc, char *argv[]) {
    double min_real, max_real, min_imag, max_imag;

    min_real = -2.0;
    max_real = 1.0;
    min_imag = -1.5;
    max_imag = 1.5;

    draw_mandelbrot(min_real, max_real, min_imag, max_imag);

    return 0;
}