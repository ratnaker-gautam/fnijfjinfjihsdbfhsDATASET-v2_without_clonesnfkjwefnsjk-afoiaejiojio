//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <stdbool.h>

// Constants
const double COMPLEX_ZERO = 0 + 0 * I;
const double MAX_ITERATIONS = 1000;
const double RADIUS_SQUARED = 2 * 2; // 2 is the escape radius

// Function Declarations
double complex mandelbrot(double complex z, double complex c);
int iterate_mandelbrot(double complex z, double complex c);

int main(void) {
    // Get the dimensions of the image
    int width, height;
    printf("Enter the width and height of the image: ");
    scanf("%d %d", &width, &height);

    // Create the image
    FILE *fp = fopen("mandelbrot.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);

    // Iterate over each pixel in the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Convert the pixel coordinates to complex coordinates
            double complex c = ((x - width / 2) * 4.0 / width) + ((height / 2 - y) * 4.0 / height) * I;

            // Iterate the Mandelbrot function
            int iterations = iterate_mandelbrot(COMPLEX_ZERO, c);

            // Color the pixel
            int color = 255 * iterations / MAX_ITERATIONS;
            fprintf(fp, "%d %d %d ", color, color, color);
        }
    }

    // Close the file
    fclose(fp);

    return 0;
}

double complex mandelbrot(double complex z, double complex c) {
    return z * z + c;
}

int iterate_mandelbrot(double complex z, double complex c) {
    int iterations = 0;

    while (cabs(z) < RADIUS_SQUARED && iterations < MAX_ITERATIONS) {
        z = mandelbrot(z, c);
        iterations++;
    }

    return iterations;
}