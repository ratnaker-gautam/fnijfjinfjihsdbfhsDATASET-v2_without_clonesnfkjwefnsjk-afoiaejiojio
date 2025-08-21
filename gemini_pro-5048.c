//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// Define the complex number type
typedef struct {
    double real;
    double imaginary;
} complex_t;

// Create a new complex number
complex_t complex_new(double real, double imaginary) {
    complex_t c;
    c.real = real;
    c.imaginary = imaginary;
    return c;
}

// Add two complex numbers
complex_t complex_add(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real + b.real;
    c.imaginary = a.imaginary + b.imaginary;
    return c;
}

// Multiply two complex numbers
complex_t complex_multiply(complex_t a, complex_t b) {
    complex_t c;
    c.real = a.real * b.real - a.imaginary * b.imaginary;
    c.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return c;
}

// Calculate the square of a complex number
complex_t complex_square(complex_t a) {
    return complex_multiply(a, a);
}

// Calculate the absolute value of a complex number
double complex_abs(complex_t a) {
    return sqrt(a.real * a.real + a.imaginary * a.imaginary);
}

// Generate a Mandelbrot set
int generate_mandelbrot(complex_t c, int max_iterations) {
    int iterations = 0;
    complex_t z = complex_new(0.0, 0.0);

    while (iterations < max_iterations && complex_abs(z) <= 2.0) {
        z = complex_add(complex_square(z), c);
        iterations++;
    }

    return iterations;
}

// Print a Mandelbrot set to a text file
void print_mandelbrot(int width, int height, int max_iterations) {
    FILE *file = fopen("mandelbrot.txt", "w");

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double real = (x - width / 2.0) / (width / 4.0);
            double imaginary = (y - height / 2.0) / (height / 4.0);
            complex_t c = complex_new(real, imaginary);

            int iterations = generate_mandelbrot(c, max_iterations);

            fprintf(file, "%d ", iterations);
        }

        fprintf(file, "\n");
    }

    fclose(file);
}

int main() {
    int width = 800;
    int height = 600;
    int max_iterations = 100;

    print_mandelbrot(width, height, max_iterations);

    return 0;
}