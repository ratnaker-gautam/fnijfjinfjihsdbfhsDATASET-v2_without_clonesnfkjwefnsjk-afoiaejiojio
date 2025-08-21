//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    // Create a file to store the fractal in
    FILE *fp = fopen("fractal.ppm", "w");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        return EXIT_FAILURE;
    }

    // Write the header for the PPM file
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Iterate over each pixel in the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to complex coordinates
            double cx = (2.0 * x / WIDTH) - 1.5;
            double cy = (2.0 * y / HEIGHT) - 1.0;

            // Initialize the complex variable z
            double complex z = 0;

            // Iterate over the complex function
            int iterations = 0;
            while (cabs(z) < 2 && iterations < 100) {
                z = z * z + cx + cy * I;
                iterations++;
            }

            // If z escaped, color the pixel black
            if (iterations == 100) {
                fprintf(fp, "0 0 0 ");
            } else {
                // Otherwise, color the pixel based on the number of iterations
                int r = 255 * iterations / 100;
                int g = 255 * (100 - iterations) / 100;
                int b = 255 * (100 - iterations) / 100;
                fprintf(fp, "%d %d %d ", r, g, b);
            }
        }
    }

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}