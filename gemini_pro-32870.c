//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

#define MAX_ITERATIONS 256

typedef struct {
    double real;
    double imaginary;
} complex_number;

complex_number add_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

complex_number multiply_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

double magnitude_complex(complex_number a) {
    return sqrt(a.real * a.real + a.imaginary * a.imaginary);
}

int mandelbrot_iteration(complex_number c, int max_iterations) {
    complex_number z;
    z.real = 0;
    z.imaginary = 0;
    int iterations = 0;
    while (iterations < max_iterations && magnitude_complex(z) < 2) {
        z = add_complex(multiply_complex(z, z), c);
        iterations++;
    }
    return iterations;
}

int main() {
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2) * 4.0 / WIDTH;
            double imaginary = (y - HEIGHT / 2) * 4.0 / HEIGHT;
            complex_number c;
            c.real = real;
            c.imaginary = imaginary;
            int iterations = mandelbrot_iteration(c, MAX_ITERATIONS);
            int color = iterations * 255 / MAX_ITERATIONS;
            fprintf(fp, "%d %d %d ", color, color, color);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
    return 0;
}