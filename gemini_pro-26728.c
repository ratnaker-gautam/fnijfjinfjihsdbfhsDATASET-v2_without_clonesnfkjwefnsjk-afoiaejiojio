//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    // Create a file to write the image to.
    FILE *fp = fopen("fractal.ppm", "w");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Write the PPM header.
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Create a complex plane.
    double complex c = 0;
    double complex z = 0;

    // Iterate over each pixel in the image.
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to complex coordinates.
            c = ((double)x / WIDTH - 0.5) + ((double)y / HEIGHT - 0.5) * I;

            // Iterate the complex function.
            for (int i = 0; i < 255; i++) {
                z = z * z + c;

                // If the complex function diverges, set the pixel to black.
                if (cabs(z) > 2) {
                    fprintf(fp, "0 0 0 ");
                    break;
                }
            }

            // If the complex function converges, set the pixel to white.
            if (cabs(z) <= 2) {
                fprintf(fp, "255 255 255 ");
            }
        }

        // Add a newline character to the end of the line.
        fprintf(fp, "\n");
    }

    // Close the file.
    fclose(fp);

    return EXIT_SUCCESS;
}