//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y, int iterations) {
    double real = 0, imag = 0;
    int i;
    for (i = 0; i < iterations; i++) {
        real = real*real - imag*imag + x;
        imag = 2*real*imag + y;
        if (real*real + imag*imag > 4) {
            return i;
        }
    }
    return iterations;
}

void draw_mandelbrot(double x, double y, int iterations) {
    int color = mandelbrot(x, y, iterations);
    if (color == iterations) {
        printf("  ");
    } else {
        printf("%c", 219 - color*8);
    }
}

int main() {
    srand(time(NULL));
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }
    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    double xmin = -2.0, xmax = 1.0, ymin = -1.5, ymax = 1.5;
    double dx = (xmax - xmin) / WIDTH;
    double dy = (ymax - ymin) / HEIGHT;
    int max_iterations = MAX_ITERATIONS;
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            double x = xmin + j*dx;
            double y = ymin + i*dy;
            int iterations = mandelbrot(x, y, max_iterations);
            draw_mandelbrot(x, y, iterations);
        }
    }
    fclose(fp);
    printf("Mandelbrot set saved as mandelbrot.ppm\n");
    return 0;
}