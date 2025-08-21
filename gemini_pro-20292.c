//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

// Define the Mandelbrot set function f(z) = z^2 + c
double complex f(double complex z, double complex c) {
    return cpow(z, 2) + c;
}

// Calculate the number of iterations required to escape the Mandelbrot set
int escape_time(double complex c, int max_iter) {
    double complex z = 0;
    int iter;
    for (iter = 0; iter < max_iter; iter++) {
        z = f(z, c);
        if (cabs(z) > 2) {
            break;
        }
    }
    return iter;
}

// Generate a Mandelbrot set image
void generate_image(int width, int height, int max_iter, double min_x, double max_x, double min_y, double max_y) {
    int x, y;
    double complex c;
    FILE *fp = fopen("mandelbrot.ppm", "w");

    // Write header information for PPM file
    fprintf(fp, "P3\n%d %d\n255\n", width, height);

    // Iterate over each pixel in the image
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            // Calculate the complex number c for the pixel
            c = min_x + (max_x - min_x) * x / width + I * (min_y + (max_y - min_y) * y / height);

            // Calculate the escape time for c
            int iter = escape_time(c, max_iter);

            // Write the pixel color to the PPM file
            int color = 255 * iter / max_iter;
            fprintf(fp, "%d %d %d ", color, color, color);
        }
    }

    fclose(fp);
}

// Main function
int main() {
    // Define the image parameters
    int width = 800;
    int height = 600;
    int max_iter = 256;
    double min_x = -2.0;
    double max_x = 1.0;
    double min_y = -1.5;
    double max_y = 1.5;

    // Generate the Mandelbrot set image
    generate_image(width, height, max_iter, min_x, max_x, min_y, max_y);

    return 0;
}