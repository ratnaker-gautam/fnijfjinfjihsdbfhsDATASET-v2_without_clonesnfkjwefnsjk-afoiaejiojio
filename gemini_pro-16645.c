//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: rigorous
#include <complex.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    // Create a file to store the fractal image
    FILE *fp = fopen("fractal.ppm", "w");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Write the header of the PPM file
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Iterate over each pixel in the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to complex coordinates
            double cx = (x - WIDTH / 2) * 4.0 / WIDTH;
            double cy = (y - HEIGHT / 2) * 4.0 / HEIGHT;

            // Initialize the complex number c
            double complex c = cx + I * cy;

            // Initialize the complex number z
            double complex z = 0;

            // Iterate over the complex number z
            int iterations = 0;
            while (cabs(z) < 2 && iterations < 255) {
                // Calculate the next value of z
                z = z * z + c;

                // Increment the number of iterations
                iterations++;
            }

            // Write the color of the pixel to the file
            fprintf(fp, "%d %d %d ", iterations, iterations, iterations);
        }
    }

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}