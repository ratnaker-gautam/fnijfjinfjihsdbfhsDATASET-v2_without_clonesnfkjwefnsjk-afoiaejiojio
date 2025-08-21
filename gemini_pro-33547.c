//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 255

int main() {
    // Create a file to store the fractal image
    FILE *fp = fopen("fractal.ppm", "wb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Write the PPM header
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Iterate over each pixel in the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Calculate the complex coordinate of the pixel
            double cx = (x - WIDTH / 2.0) / (WIDTH / 4.0);
            double cy = (y - HEIGHT / 2.0) / (HEIGHT / 4.0);

            // Initialize the complex number
            double complex c = cx + cy * I;

            // Iterate the complex number using the Mandelbrot formula
            int iter = 0;
            double complex z = 0;
            while (iter < MAX_ITER && cabsl(z) < 2.0) {
                z = z * z + c;
                iter++;
            }

            // Write the pixel color to the file
            if (iter == MAX_ITER) {
                fprintf(fp, "0 0 0 ");
            } else {
                fprintf(fp, "%d %d %d ", iter % 256, (iter / 256) % 256, (iter / 65536) % 256);
            }
        }
    }

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}