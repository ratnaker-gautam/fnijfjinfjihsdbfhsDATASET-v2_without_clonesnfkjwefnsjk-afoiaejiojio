//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Complex number structure
typedef struct {
    double real;
    double imag;
} complex;

// Initialize a complex number
complex init_complex(double real, double imag) {
    complex c;
    c.real = real;
    c.imag = imag;
    return c;
}

// Add two complex numbers
complex add_complex(complex a, complex b) {
    complex c;
    c.real = a.real + b.real;
    c.imag = a.imag + b.imag;
    return c;
}

// Multiply two complex numbers
complex multiply_complex(complex a, complex b) {
    complex c;
    c.real = a.real * b.real - a.imag * b.imag;
    c.imag = a.real * b.imag + a.imag * b.real;
    return c;
}

// Compute the magnitude of a complex number
double magnitude(complex c) {
    return sqrt(c.real * c.real + c.imag * c.imag);
}

// Generate a random complex number within a given range
complex random_complex(double min_real, double max_real, double min_imag, double max_imag) {
    complex c;
    c.real = min_real + (max_real - min_real) * (double)rand() / (double)RAND_MAX;
    c.imag = min_imag + (max_imag - min_imag) * (double)rand() / (double)RAND_MAX;
    return c;
}

// Generate a fractal image
void generate_fractal(int width, int height, double min_real, double max_real, double min_imag, double max_imag, int max_iterations, char *filename) {
    // Create the output image
    FILE *fp = fopen(filename, "wb");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);

    // Iterate over each pixel in the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Compute the complex number corresponding to the pixel
            complex c = init_complex(min_real + (max_real - min_real) * (double)x / (double)width, min_imag + (max_imag - min_imag) * (double)y / (double)height);

            // Initialize the Mandelbrot iteration
            complex z = init_complex(0, 0);
            int iterations = 0;

            // Iterate until the magnitude of z exceeds 2 or the maximum number of iterations is reached
            while (magnitude(z) <= 2 && iterations < max_iterations) {
                z = add_complex(multiply_complex(z, z), c);
                iterations++;
            }

            // Color the pixel based on the number of iterations
            int color = (int)(255 * (double)iterations / (double)max_iterations);
            fprintf(fp, "%d %d %d ", color, color, color);
        }
    }

    // Close the output image
    fclose(fp);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a fractal image
    generate_fractal(1024, 768, -2.0, 1.0, -1.5, 1.5, 1000, "fractal.ppm");

    return 0;
}