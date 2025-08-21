//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Complex number structure
typedef struct {
    double real;
    double imag;
} complex;

// Mandelbrot set function
int mandelbrot(complex c, int max_iterations) {
    complex z = {0, 0};
    int i;

    for (i = 0; i < max_iterations; i++) {
        // Calculate z^2 + c
        z.real = z.real * z.real - z.imag * z.imag + c.real;
        z.imag = 2 * z.real * z.imag + c.imag;

        // Check if z has escaped the Mandelbrot set
        if (fabs(z.real) > 2 || fabs(z.imag) > 2) {
            return i;
        }
    }

    // z has not escaped the Mandelbrot set
    return max_iterations;
}

// Generate a Mandelbrot set image
void generate_mandelbrot(int width, int height, int max_iterations) {
    // Create a file to store the image
    FILE *fp = fopen("mandelbrot.ppm", "w");

    // Write the header information to the file
    fprintf(fp, "P3\n%d %d\n255\n", width, height);

    // Iterate over each pixel in the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Calculate the complex number corresponding to the pixel
            complex c = {
                (4.0 * x / width - 2.0),
                (4.0 * y / height - 2.0)
            };

            // Calculate the number of iterations for the pixel
            int iterations = mandelbrot(c, max_iterations);

            // Convert the number of iterations to a color
            int color = (iterations * 255) / max_iterations;

            // Write the color to the file
            fprintf(fp, "%d %d %d ", color, color, color);
        }
    }

    // Close the file
    fclose(fp);
}

// Main function
int main() {
    // Set the dimensions of the image
    int width = 800;
    int height = 600;

    // Set the maximum number of iterations
    int max_iterations = 1000;

    // Generate the Mandelbrot set image
    generate_mandelbrot(width, height, max_iterations);

    return 0;
}