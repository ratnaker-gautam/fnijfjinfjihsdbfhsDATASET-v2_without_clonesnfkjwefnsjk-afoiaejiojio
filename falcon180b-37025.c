//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.1415926535897932384626433832795
#define MAX_ITERATIONS 1000
#define EPSILON 0.0001

// Function to calculate the Mandelbrot value for a given complex number
double mandelbrot(double real, double imag) {
    double zr = 0.0, zi = 0.0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (zr * zr + zi * zi) < EPSILON) {
        double new_zr = zr * zr - zi * zi + real;
        double new_zi = 2.0 * zr * zi + imag;
        zr = new_zr;
        zi = new_zi;
        iterations++;
    }

    return iterations;
}

// Function to generate a Mandelbrot image
void generate_image(double left, double right, double top, double bottom, double width, double height, int max_iterations) {
    FILE *fp = fopen("mandelbrot.pbm", "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", width, height, max_iterations);

    // Iterate over each pixel in the image
    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            // Map pixel coordinates to complex plane
            double real = left + (right - left) * x / (width - 1);
            double imag = top + (bottom - top) * y / (height - 1);

            // Calculate Mandelbrot value for this pixel
            double value = mandelbrot(real, imag);

            // Map value to grayscale color
            int color = value * 255 / max_iterations;

            // Write pixel to output file
            fputc(color, fp);
            fputc(color, fp);
            fputc(color, fp);
        }
    }

    fclose(fp);
}

int main() {
    double left = -2.0, right = 1.0, top = -1.5, bottom = 1.5;
    double width = 800.0, height = 600.0;
    int max_iterations = 1000;

    generate_image(left, right, top, bottom, width, height, max_iterations);

    return 0;
}