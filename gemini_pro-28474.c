//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <unistd.h>

// generate a complex number with real and imaginary parts
complex double cnum(double real, double imag) {
    return real + imag * I;
}

// perform the mandelbrot calculation for a given complex number
int mandelbrot(complex double c, int max_iterations) {
    complex double z = c;
    for (int i = 0; i < max_iterations; i++) {
        z = cpow(z, 2) + c;
        if (cabs(z) > 2) {
            return i;
        }
    }
    return max_iterations;
}

// generate a mandelbrot set image to a file
void generate_mandelbrot(char *filename, int width, int height, double xmin, double xmax, double ymin, double ymax, int max_iterations) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    // write the header
    fprintf(fp, "P6\n%d %d\n255\n", width, height);

    // calculate the pixel values
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double real = xmin + (xmax - xmin) * x / width;
            double imag = ymin + (ymax - ymin) * y / height;
            complex double c = cnum(real, imag);
            int iterations = mandelbrot(c, max_iterations);

            // write the pixel value
            unsigned char color = 255 * iterations / max_iterations;
            fputc(color, fp);
            fputc(color, fp);
            fputc(color, fp);
        }
    }

    // close the file
    fclose(fp);
}

int main(int argc, char *argv[]) {
    // parse the command line arguments
    if (argc != 10) {
        fprintf(stderr, "usage: %s filename width height xmin xmax ymin ymax max_iterations\n", argv[0]);
        exit(1);
    }
    char *filename = argv[1];
    int width = atoi(argv[2]);
    int height = atoi(argv[3]);
    double xmin = atof(argv[4]);
    double xmax = atof(argv[5]);
    double ymin = atof(argv[6]);
    double ymax = atof(argv[7]);
    int max_iterations = atoi(argv[8]);

    // generate the mandelbrot set image
    generate_mandelbrot(filename, width, height, xmin, xmax, ymin, ymax, max_iterations);

    return 0;
}