//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Define the maximum iterations */
#define MAX_ITERATIONS 100000

/* Define the escape time algorithm */
int escape_time(double x, double y, int max_iterations) {
    int iterations = 0;
    double zx = 0, zy = 0;
    while (iterations < max_iterations && zx * zx + zy * zy < 4) {
        double temp = zx * zx - zy * zy + x;
        zy = 2 * zx * zy + y;
        zx = temp;
        iterations++;
    }
    return iterations;
}

/* Define the fractal generation function */
void generate_fractal(double xmin, double xmax, double ymin, double ymax, int width, int height) {
    FILE *fp;
    fp = fopen("fractal.ppm", "wb");

    /* Write the PPM header */
    fprintf(fp, "P6\n%d %d\n%d\n", width, height, 255);

    /* Iterate over each pixel in the image */
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            /* Convert the pixel coordinates to complex numbers */
            double real = xmin + (xmax - xmin) * x / (width - 1);
            double imag = ymin + (ymax - ymin) * y / (height - 1);

            /* Calculate the color of the pixel based on the number of iterations */
            int iterations = escape_time(real, imag, MAX_ITERATIONS);
            double hue = (double)iterations / MAX_ITERATIONS;
            int red = 255 * hue;
            int green = 255;
            int blue = 255 * (1 - hue);

            /* Write the pixel data to the file */
            fprintf(fp, "%d %d %d\n", red, green, blue);
        }
    }

    /* Close the file */
    fclose(fp);
}

/* Main function */
int main() {
    /* Define the fractal parameters */
    double xmin = -2;
    double xmax = 1;
    double ymin = -1.5;
    double ymax = 1.5;
    int width = 800;
    int height = 600;

    /* Generate the fractal */
    generate_fractal(xmin, xmax, ymin, ymax, width, height);

    return 0;
}