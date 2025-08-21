//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Surprise! A Mandelbrot set generator!
int main() {
    // Set up the image
    int width = 800;
    int height = 600;
    unsigned char image[width * height * 3];

    // Set up the fractal parameters
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;
    int max_iterations = 256;

    // Iterate over each pixel in the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Convert the pixel coordinates to complex coordinates
            double cx = xmin + (xmax - xmin) * x / width;
            double cy = ymin + (ymax - ymin) * y / height;

            // Perform the Mandelbrot iteration
            double zx = 0.0;
            double zy = 0.0;
            int iterations = 0;
            while (zx * zx + zy * zy <= 4.0 && iterations < max_iterations) {
                double temp = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                zx = temp;
                iterations++;
            }

            // Color the pixel based on the number of iterations
            if (iterations == max_iterations) {
                image[(y * width + x) * 3] = 0; // Black
                image[(y * width + x) * 3 + 1] = 0; // Black
                image[(y * width + x) * 3 + 2] = 0; // Black
            } else {
                image[(y * width + x) * 3] = (iterations % 256) * 255 / max_iterations; // Red
                image[(y * width + x) * 3 + 1] = (iterations % 256) * 255 / max_iterations; // Green
                image[(y * width + x) * 3 + 2] = (iterations % 256) * 255 / max_iterations; // Blue
            }
        }
    }

    // Write the image to a file
    FILE *file = fopen("mandelbrot.ppm", "wb");
    fprintf(file, "P6\n%d %d\n255\n", width, height);
    fwrite(image, sizeof(unsigned char), width * height * 3, file);
    fclose(file);

    return 0;
}