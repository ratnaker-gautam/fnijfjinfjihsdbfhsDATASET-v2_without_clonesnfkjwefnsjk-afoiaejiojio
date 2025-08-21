//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: detailed
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// Defining the Mandelbrot Set function
double complex mandelbrot(double complex z, int max_iterations) {
    double complex c = z;
    for (int i = 0; i < max_iterations; i++) {
        z = z * z + c;
        if (cabs(z) > 2) {
            return z;
        }
    }
    return 0;
}

// Generating a Mandelbrot Set image
int main() {
    // Defining the image dimensions
    int width = 800;
    int height = 600;

    // Creating a 2D array to store the image data
    int image[height][width];

    // Setting the complex plane boundaries
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;

    // Iterating through each pixel in the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Mapping the pixel coordinates to the complex plane
            double complex z = xmin + (xmax - xmin) * x / width + (ymax - ymin) * y / height * I;

            // Calculating the number of iterations for the given pixel
            int iterations = mandelbrot(z, 256);

            // Setting the pixel color based on the number of iterations
            if (iterations == 0) {
                image[y][x] = 0;  // Black
            } else {
                image[y][x] = iterations % 256;  // Color based on the iteration count
            }
        }
    }

    // Writing the image data to a file
    FILE *fp = fopen("mandelbrot.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            fprintf(fp, "%d %d %d ", image[y][x], image[y][x], image[y][x]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);

    return 0;
}