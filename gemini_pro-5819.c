//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    // Create a file to store the fractal image
    FILE *fp = fopen("fractal.ppm", "wb");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Write the header for the PPM file
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Create a complex plane
    double complex plane[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            plane[i][j] = (i - WIDTH / 2) * 4.0 / WIDTH + (j - HEIGHT / 2) * 4.0 / HEIGHT * I;
        }
    }

    // Iterate through each pixel in the complex plane
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            // Calculate the number of iterations it takes for the pixel to escape the Mandelbrot set
            int iterations = 0;
            double complex z = plane[i][j];
            while (cabs(z) < 2.0 && iterations < 255) {
                z = z * z + plane[i][j];
                iterations++;
            }

            // Write the color of the pixel to the PPM file
            if (iterations == 255) {
                fprintf(fp, "0 0 0 ");
            } else {
                fprintf(fp, "%d %d %d ", iterations, iterations, iterations);
            }
        }
    }

    // Close the PPM file
    fclose(fp);

    return EXIT_SUCCESS;
}