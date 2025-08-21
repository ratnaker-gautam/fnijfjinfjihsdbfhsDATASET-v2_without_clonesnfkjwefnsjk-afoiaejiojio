//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

// Define the Mandelbrot set function
double complex mandelbrot(double complex z, int max_iterations) {
    double complex c = z;
    for (int i = 0; i < max_iterations; i++) {
        z = z * z + c;
        if (cabs(z) > 2) {
            return i;
        }
    }
    return max_iterations;
}

// Generate a Mandelbrot set image
void generate_image(int width, int height, int max_iterations) {
    double complex c;
    double complex z;
    double real, imag;
    int iterations;
    FILE *fp = fopen("mandelbrot.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Calculate the complex number c for this pixel
            real = 3.0 * (x - width / 2) / width;
            imag = 2.0 * (y - height / 2) / height;
            c = real + imag * I;

            // Calculate the number of iterations required to escape the Mandelbrot set
            z = 0;
            iterations = mandelbrot(z, max_iterations);

            // Convert the number of iterations to a color
            int color = iterations * 255 / max_iterations;
            fprintf(fp, "%d %d %d ", color, color, color);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

int main() {
    // Generate a 1000x1000 Mandelbrot set image with a maximum of 1000 iterations
    generate_image(1000, 1000, 1000);
    return 0;
}