//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Complex number structure
typedef struct {
    double real;
    double imag;
} complex;

// Function to add two complex numbers
complex add(complex a, complex b) {
    complex c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

// Function to multiply two complex numbers
complex multiply(complex a, complex b) {
    complex c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

// Function to square a complex number
complex square(complex a) {
    return multiply(a, a);
}

// Function to calculate the Mandelbrot set
int mandelbrot(complex c, int max_iterations) {
    complex z = {0, 0};
    int iterations = 0;
    while (iterations < max_iterations && z.real * z.real + z.imag * z.imag < 4) {
        z = add(square(z), c);
        iterations++;
    }
    return iterations;
}

// Function to generate a fractal image
void generate_fractal(int width, int height, int max_iterations) {
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double real = (double)x / width * 3 - 2;
            double imag = (double)y / height * 3 - 1.5;
            complex c = {real, imag};
            int iterations = mandelbrot(c, max_iterations);

            // Color the pixel based on the number of iterations
            int color = 255 * iterations / max_iterations;
            fprintf(fp, "%d %d %d ", color, color, color);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main() {
    // Set the image dimensions and the maximum number of iterations
    int width = 1024;
    int height = 768;
    int max_iterations = 1000;

    // Generate the fractal image
    generate_fractal(width, height, max_iterations);

    printf("Fractal image generated successfully!\n");
    return 0;
}