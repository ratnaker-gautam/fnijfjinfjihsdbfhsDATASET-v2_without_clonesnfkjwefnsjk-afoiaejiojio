//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>

// Mandelbrot set generation function
int mandelbrot(double complex c, int max_iter) {
    double complex z = c;
    int iter = 0;
    while (cabs(z) < 2 && iter < max_iter) {
        z = z * z + c;
        iter++;
    }
    return iter;
}

// Convert a complex number to a color
int complex_to_color(double complex c, int max_iter) {
    int iter = mandelbrot(c, max_iter);
    double hue = (double)iter / max_iter;
    int r = (int)(255 * hue);
    int g = (int)(255 * (1 - hue));
    int b = (int)(255 * (1 - hue));
    return (r << 16) | (g << 8) | b;
}

// Generate a Mandelbrot set image
void generate_mandelbrot(int width, int height, int max_iter) {
    // Create an image buffer
    int *image = malloc(width * height * sizeof(int));

    // Iterate over each pixel in the image
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Convert the pixel coordinates to a complex number
            double complex c = (-2.0 + (double)x * 4.0 / width) + (-1.0 + (double)y * 2.0 / height) * I;

            // Compute the Mandelbrot set iteration count for the pixel
            int iter = mandelbrot(c, max_iter);

            // Convert the iteration count to a color
            int color = complex_to_color(c, max_iter);

            // Set the pixel color in the image buffer
            image[y * width + x] = color;
        }
    }

    // Write the image buffer to a file
    FILE *fp = fopen("mandelbrot.png", "wb");
    fwrite(image, width * height * sizeof(int), 1, fp);
    fclose(fp);

    // Free the image buffer
    free(image);
}

int main() {
    // Set the image dimensions and maximum iteration count
    int width = 500;
    int height = 500;
    int max_iter = 256;

    // Generate the Mandelbrot set image
    generate_mandelbrot(width, height, max_iter);

    return 0;
}