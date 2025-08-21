//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a complex number
typedef struct {
    double real;
    double imag;
} complex;

// Function to calculate the mandelbrot set for a given complex number
int mandelbrot(complex c, int max_iterations) {
    complex z;
    z.real = c.real;
    z.imag = c.imag;

    for (int i = 0; i < max_iterations; i++) {
        // Calculate z^2 + c
        complex z2;
        z2.real = z.real * z.real - z.imag * z.imag + c.real;
        z2.imag = 2 * z.real * z.imag + c.imag;

        // Check if z^2 + c is outside the circle of radius 2
        if (z2.real * z2.real + z2.imag * z2.imag > 4) {
            return i;
        }

        // Update z
        z = z2;
    }

    // If z^2 + c is inside the circle of radius 2 after max_iterations, then c is in the mandelbrot set
    return max_iterations;
}

// Function to print a mandelbrot set to a file
void print_mandelbrot(int width, int height, double xmin, double xmax, double ymin, double ymax, const char* filename) {
    FILE* fp = fopen(filename, "w");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Calculate the complex number c corresponding to the pixel (x, y)
            complex c;
            c.real = xmin + (xmax - xmin) * x / width;
            c.imag = ymin + (ymax - ymin) * (height - 1 - y) / height;

            // Calculate the number of iterations required for c to escape the mandelbrot set
            int iterations = mandelbrot(c, 255);

            // Convert the number of iterations to a color
            int color = 255 - iterations;

            // Write the color to the file
            fprintf(fp, "%d %d %d ", color, color, color);
        }

        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main() {
    // Set the parameters of the mandelbrot set
    int width = 1024;
    int height = 768;
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;

    // Print the mandelbrot set to a file
    print_mandelbrot(width, height, xmin, xmax, ymin, ymax, "mandelbrot.ppm");

    return 0;
}