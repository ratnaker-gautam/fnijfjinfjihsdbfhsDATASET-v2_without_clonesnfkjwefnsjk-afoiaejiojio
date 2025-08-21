//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 256

int main() {
    // Create a file to store the fractal image
    FILE *fp = fopen("fractal.ppm", "w");

    // Write the header for the PPM file
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Iterate over each pixel in the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to complex coordinates
            double c_real = (x - WIDTH / 2.0) / (WIDTH / 4.0);
            double c_imag = (y - HEIGHT / 2.0) / (HEIGHT / 4.0);

            // Initialize the complex variable z
            double complex z = 0.0;

            // Iterate the complex map z = z^2 + c
            int iterations = 0;
            while (cabs(z) < 2.0 && iterations < MAX_ITERATIONS) {
                z = z * z + c_real + c_imag * I;
                iterations++;
            }

            // Choose a color for the pixel based on the number of iterations
            int color = 0;
            if (iterations == MAX_ITERATIONS) {
                color = 0;  // Black
            } else {
                color = 255 * iterations / MAX_ITERATIONS;  // Gray
            }

            // Write the color to the PPM file
            fprintf(fp, "%d %d %d ", color, color, color);
        }
        fprintf(fp, "\n");
    }

    // Close the PPM file
    fclose(fp);

    return 0;
}