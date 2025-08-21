//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// Complex number type definition
typedef double complex cnum;

// Function to calculate the number of iterations required for a given complex number to escape the Mandelbrot set
int mandelbrot(cnum c, int maxiter) {
    cnum z = 0;
    for (int i = 0; i < maxiter; i++) {
        z = z * z + c;
        if (cabs(z) > 2) {
            return i;
        }
    }
    return maxiter;
}

// Function to generate a Mandelbrot set image
void generate_mandelbrot(int width, int height, int maxiter, const char *filename) {
    // Create a file to store the image
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Write the header information to the file
    fprintf(fp, "P3\n%d %d\n255\n", width, height);

    // Iterate over each pixel in the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Calculate the complex number corresponding to the pixel
            cnum c = -2.0 + (3.0 * x / width) + (2.0 * y / height) * I;

            // Calculate the number of iterations required for the complex number to escape the Mandelbrot set
            int iterations = mandelbrot(c, maxiter);

            // Convert the number of iterations to a color value
            int color = 255 * iterations / maxiter;

            // Write the color value to the file
            fprintf(fp, "%d %d %d\n", color, color, color);
        }
    }

    // Close the file
    fclose(fp);
}

int main() {
    // Generate a Mandelbrot set image with a width of 800 pixels, a height of 600 pixels, and a maximum iteration count of 1000
    generate_mandelbrot(800, 600, 1000, "mandelbrot.ppm");

    return 0;
}