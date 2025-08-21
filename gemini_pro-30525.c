//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double real;
    double imaginary;
} complex_number;

complex_number add_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real + b.real;
    result.imaginary = a.imaginary + b.imaginary;
    return result;
}

complex_number multiply_complex(complex_number a, complex_number b) {
    complex_number result;
    result.real = a.real * b.real - a.imaginary * b.imaginary;
    result.imaginary = a.real * b.imaginary + a.imaginary * b.real;
    return result;
}

int main() {
    // Create a file to store the fractal image
    FILE *fp = fopen("fractal.ppm", "w");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Write the header for the PPM file
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    // Iterate over each pixel in the image
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinates to a complex number in the Mandelbrot set
            complex_number c;
            c.real = (x - WIDTH / 2.0) / (WIDTH / 4.0);
            c.imaginary = (y - HEIGHT / 2.0) / (HEIGHT / 4.0);

            // Initialize z to 0
            complex_number z;
            z.real = 0;
            z.imaginary = 0;

            // Iterate the Mandelbrot function
            int iterations = 0;
            while (iterations < 256 && z.real * z.real + z.imaginary * z.imaginary < 4.0) {
                z = add_complex(multiply_complex(z, z), c);
                iterations++;
            }

            // Write the pixel color to the file
            int color = 255 * iterations / 256;
            fprintf(fp, "%d %d %d ", color, color, color);
        }
    }

    // Close the file
    fclose(fp);

    return EXIT_SUCCESS;
}