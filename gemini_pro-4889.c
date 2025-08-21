//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 100

typedef struct {
    double real;
    double imaginary;
} complex_number;

complex_number complex_add(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

complex_number complex_multiply(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

int mandelbrot(complex_number c) {
    int iterations = 0;
    complex_number z;
    z.real = 0;
    z.imaginary = 0;
    while (iterations < MAX_ITERATIONS && z.real * z.real + z.imaginary * z.imaginary < 4) {
        z = complex_add(complex_multiply(z, z), c);
        iterations++;
    }
    return iterations;
}

int main() {
    FILE *fp = fopen("mandelbrot.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2.0) / (WIDTH / 4.0);
            double imaginary = (y - HEIGHT / 2.0) / (HEIGHT / 4.0);
            complex_number c;
            c.real = real;
            c.imaginary = imaginary;
            int iterations = mandelbrot(c);
            int color = iterations * 255 / MAX_ITERATIONS;
            fprintf(fp, "%d %d %d ", color, color, color);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
    return 0;
}