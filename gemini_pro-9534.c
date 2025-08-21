//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: inquisitive
// A mind-boggling Fractal Art Generator in C? Let's dive into the unknown!

#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

// Some fancy colors to paint our fractals
typedef struct {
    double r, g, b;
} color;

// Our fractal function - the Mandelbrot set
double complex mandelbrot(double complex z, int max_iterations) {
    double complex c = z;
    for (int i = 0; i < max_iterations; i++) {
        z = z*z + c;
        if (cabs(z) > 2) return i;
    }
    return max_iterations;
}

// Mapping the complex plane to the screen coordinates
double map_complex_to_screen(double complex z, double width, double height) {
    double real = creal(z);
    double imag = cimag(z);
    return width * (real - (-2.5)) / (1 + 2.5) + height * (imag - (-1)) / (1 + 1);
}

// Generating a color gradient for our fractal
color get_color(double value, int max_iterations) {
    color c;
    if (value == max_iterations) {
        c.r = 0;
        c.g = 0;
        c.b = 0;
    } else {
        double hue = value / max_iterations;
        c.r = sin(hue * 2 * M_PI);
        c.g = sin(hue * 2 * M_PI + 2 * M_PI / 3);
        c.b = sin(hue * 2 * M_PI + 4 * M_PI / 3);
    }
    return c;
}

int main() {
    // Let's set up the canvas
    int width = 800;
    int height = 600;
    int max_iterations = 256;

    // Time to paint!
    FILE *fp = fopen("fractal.ppm", "w");
    fprintf(fp, "P3\n%d %d\n255\n", width, height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Mapping the pixel to the complex plane
            double complex z = -2.5 + (x / (double)width) * (1 + 2.5) + (-1 + (y / (double)height) * (1 + 1)) * I;

            // Calculating the number of iterations for the pixel
            double value = mandelbrot(z, max_iterations);

            // Assigning a color to the pixel
            color c = get_color(value, max_iterations);

            // Writing the pixel's color to the file
            fprintf(fp, "%d %d %d\n", (int)(255 * c.r), (int)(255 * c.g), (int)(255 * c.b));
        }
    }

    fclose(fp);

    printf("Your mind-bending fractal art is ready in 'fractal.ppm'. Enjoy the visual treat!\n");

    return 0;
}