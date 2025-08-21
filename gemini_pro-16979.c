//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: standalone
#include <complex.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600

// Fractal parameters
#define MAX_ITERATIONS 256
#define ZOOM 2.0
#define CENTER_X -0.5
#define CENTER_Y 0.0

// Color palette
const char *palette = ".,:;!*#%@";

// Create a complex number from two floats
complex double cnum(double real, double imag) {
    return real + imag * I;
}

// Iterate the Mandelbrot function
int mandelbrot(complex double c) {
    complex double z = 0;
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        z = z * z + c;
        if (cabs(z) > 2.0) {
            return i;
        }
    }
    return MAX_ITERATIONS;
}

// Convert a complex number to a pixel coordinate
void pixel(complex double c, int *x, int *y) {
    *x = (int)((creal(c) - CENTER_X) * WIDTH / (2.0 * ZOOM));
    *y = (int)((cimag(c) - CENTER_Y) * HEIGHT / (2.0 * ZOOM));
}

// Generate the fractal image
void generate_image() {
    // Create the output file
    FILE *fp = fopen("mandelbrot.pgm", "w");
    if (fp == NULL) {
        perror("Error opening output file");
        exit(1);
    }
    // Write the header
    fprintf(fp, "P2\n%d %d\n255\n", WIDTH, HEIGHT);
    // Iterate over each pixel
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Convert the pixel coordinate to a complex number
            complex double c = cnum(CENTER_X + x * 2.0 * ZOOM / WIDTH, CENTER_Y + y * 2.0 * ZOOM / HEIGHT);
            // Iterate the Mandelbrot function
            int iterations = mandelbrot(c);
            // Convert the iterations to a color
            char color = palette[iterations % strlen(palette)];
            // Write the color to the output file
            fprintf(fp, "%c", color);
        }
        fprintf(fp, "\n");
    }
    // Close the output file
    fclose(fp);
}

int main() {
    generate_image();
    return 0;
}