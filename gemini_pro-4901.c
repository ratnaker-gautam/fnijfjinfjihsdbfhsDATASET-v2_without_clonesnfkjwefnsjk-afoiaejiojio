//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

int main(void) {
    // Create a file to store the fractal image
    FILE *fp = fopen("fractal.ppm", "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Write the header for the PPM file
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Iterate over each pixel in the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to a complex number
            double cx = (4.0 * x / WIDTH) - 2.0;
            double cy = (4.0 * y / HEIGHT) - 2.0;
            double complex c = cx + cy * I;

            // Iterate the complex number through the Mandelbrot set
            int iterations = 0;
            double complex z = 0;
            while (cabs(z) < 2.0 && iterations < 1000) {
                z = z * z + c;
                iterations++;
            }

            // If the complex number escaped the Mandelbrot set,
            // color the pixel black
            if (cabs(z) >= 2.0) {
                fprintf(fp, "0 0 0 ");
            } else {
                // Otherwise, color the pixel according to the number
                // of iterations it took to escape the Mandelbrot set
                int color = iterations * 255 / 1000;
                fprintf(fp, "%d %d %d ", color, color, color);
            }
        }
    }

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}