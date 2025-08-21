//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: secure
#include <complex.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600

#define MAX_ITERATIONS 1000

#define MANDELBROT_SET_RADIUS 2.0

// Function to calculate the number of iterations required for a given complex number to escape the Mandelbrot set.
int mandelbrot_iterations(double complex c) {
    double complex z = 0;
    int iterations = 0;

    while (cabs(z) < MANDELBROT_SET_RADIUS && iterations < MAX_ITERATIONS) {
        z = z * z + c;
        iterations++;
    }

    return iterations;
}

// Function to generate a Mandelbrot set fractal image.
void generate_mandelbrot_set(unsigned char *pixels) {
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;

    double dx = (xmax - xmin) / WIDTH;
    double dy = (ymax - ymin) / HEIGHT;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double complex c = xmin + x * dx + (ymax - y * dy) * I;
            int iterations = mandelbrot_iterations(c);

            // If the complex number escaped the Mandelbrot set, color the pixel black.
            if (iterations == MAX_ITERATIONS) {
                pixels[y * WIDTH + x] = 0;
            } else {
                // Color the pixel based on the number of iterations required to escape the Mandelbrot set.
                pixels[y * WIDTH + x] = 255 * iterations / MAX_ITERATIONS;
            }
        }
    }
}

// Main function.
int main() {
    // Allocate memory for the image.
    unsigned char *pixels = malloc(WIDTH * HEIGHT);

    // Generate the Mandelbrot set fractal image.
    generate_mandelbrot_set(pixels);

    // Write the image to a file.
    FILE *file = fopen("mandelbrot.ppm", "wb");
    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(pixels, 1, WIDTH * HEIGHT, file);
    fclose(file);

    // Free the memory allocated for the image.
    free(pixels);

    return 0;
}