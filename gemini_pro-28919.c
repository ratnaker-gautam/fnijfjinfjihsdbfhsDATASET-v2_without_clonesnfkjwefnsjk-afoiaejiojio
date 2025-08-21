//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

double complex map_to_complex(int x, int y) {
    return (x - WIDTH / 2) / (0.5 * WIDTH) + I * (y - HEIGHT / 2) / (0.5 * HEIGHT);
}

int main() {
    // Create a file to store the fractal image.
    FILE *fp = fopen("fractal.ppm", "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Write the PPM header.
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Iterate over each pixel in the image.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Map the pixel coordinates to a complex number.
            double complex c = map_to_complex(x, y);

            // Initialize the complex number z to c.
            double complex z = c;

            // Iterate z = z^2 + c until z escapes the Mandelbrot set or the maximum number of iterations is reached.
            int iterations = 0;
            while (cabs(z) <= 2 && iterations < MAX_ITERATIONS) {
                z = z * z + c;
                iterations++;
            }

            // If z escaped the Mandelbrot set, color the pixel black.
            if (iterations == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0 ");
            } 
            // Otherwise, color the pixel based on how many iterations it took for z to escape the Mandelbrot set.
            else {
                int color = 255 * iterations / MAX_ITERATIONS;
                fprintf(fp, "%d %d %d ", color, color, color);
            }
        }
        fprintf(fp, "\n");
    }

    // Close the file.
    fclose(fp);

    return EXIT_SUCCESS;
}