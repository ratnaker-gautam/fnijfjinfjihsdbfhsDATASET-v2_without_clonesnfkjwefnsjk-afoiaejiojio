//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 800

typedef struct {
    double real;
    double imaginary;
} complex_number;

complex_number add(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

complex_number subtract(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real - b.real;
    result.imaginary = a.imaginary - b.imaginary;
    return result;
}

complex_number multiply(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

double magnitude(complex_number a) {
    return sqrt(a.real * a.real + a.imaginary * a.imaginary);
}

int main() {
    // Create the output image
    FILE *fp = fopen("fractal.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Set the initial parameters
    double xmin = -2.0;
    double xmax = 2.0;
    double ymin = -2.0;
    double ymax = 2.0;
    int max_iterations = 255;

    // Iterate over each pixel in the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to the complex plane
            double c_real = xmin + (x / (double)WIDTH) * (xmax - xmin);
            double c_imaginary = ymin + (y / (double)HEIGHT) * (ymax - ymin);
            complex_number c = {c_real, c_imaginary};

            // Initialize the z value
            complex_number z = {0.0, 0.0};

            // Iterate the Mandelbrot function
            int iterations = 0;
            while (iterations < max_iterations && magnitude(z) < 2.0) {
                z = add(multiply(z, z), c);
                iterations++;
            }

            // Write the pixel color to the output image
            int color = 255 - (iterations * 255 / max_iterations);
            fprintf(fp, "%d %d %d ", color, color, color);
        }
    }

    // Close the output image
    fclose(fp);

    return 0;
}