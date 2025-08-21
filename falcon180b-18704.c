//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_SCHEME 1 //1 for red-yellow-green, 2 for blue-purple-red

int mandelbrot(double real, double imag, int iterations) {
    double zr = 0, zi = 0;
    for (int i = 0; i < iterations; i++) {
        double zr_new = zr*zr - zr + real;
        double zi_new = 2*zi*zi + imag;
        zr = zr_new;
        zi = zi_new;
        if (zr*zr + zi*zi > 4) {
            return i;
        }
    }
    return iterations;
}

void draw_mandelbrot(int x, int y, int width, int height, int max_iterations, int color_scheme) {
    double xmin = -2.0, xmax = 1.0, ymin = -1.5, ymax = 1.5;
    double xscale = (xmax - xmin) / width;
    double yscale = (ymax - ymin) / height;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            double real = xmin + j*xscale;
            double imag = ymin + i*yscale;

            int iterations = mandelbrot(real, imag, max_iterations);

            if (color_scheme == 1) {
                double hue = (double)iterations / max_iterations;
                int red = 255 * hue;
                int green = 255;
                int blue = 0;
            } else if (color_scheme == 2) {
                double hue = (double)iterations / max_iterations;
                int red = 0;
                int green = 255 * hue;
                int blue = 255;
            }

            printf("%d ", iterations);
        }
        printf("\n");
    }
}

int main() {
    int max_iterations = MAX_ITERATIONS;
    int color_scheme = COLOR_SCHEME;

    draw_mandelbrot(0, 0, WIDTH, HEIGHT, max_iterations, color_scheme);

    return 0;
}