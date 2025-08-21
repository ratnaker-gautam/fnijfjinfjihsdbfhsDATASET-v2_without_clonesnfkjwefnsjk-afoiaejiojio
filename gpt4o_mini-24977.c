//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

// Function to map pixel coordinates to complex plane
void pixelToComplex(int x, int y, double *real, double *imag) {
    *real = (x - WIDTH / 2.0) * 4.0 / WIDTH;
    *imag = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
}

// Function to compute the Mandelbrot set
int mandelbrot(double real, double imag) {
    double r = 0.0, i = 0.0, r2 = 0.0, i2 = 0.0;
    int iter = 0;

    while (r2 + i2 <= 4.0 && iter < MAX_ITER) {
        i = 2 * r * i + imag;
        r = r2 - i2 + real;
        r2 = r * r;
        i2 = i * i;
        iter++;
    }
    return iter;
}

// Function to generate the Mandelbrot set image
void generateMandelbrotImage() {
    FILE *image = fopen("mandelbrot.ppm", "w");
    if (image == NULL) {
        fprintf(stderr, "Could not create image file\n");
        exit(1);
    }

    fprintf(image, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real, imag;
            pixelToComplex(x, y, &real, &imag);
            int iter = mandelbrot(real, imag);

            // Color based on iteration count
            int r = (iter % 256);
            int g = (255 - (iter % 256));
            int b = (iter == MAX_ITER) ? 0 : (iter % 256) / 2;

            fprintf(image, "%d %d %d ", r, g, b);
        }
    }
    fclose(image);
}

// Function to print usage
void printUsage() {
    printf("Usage: ./fractal_generator\n");
    printf("Generates a Mandelbrot fractal and saves as mandelbrot.ppm\n");
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 1) {
        printUsage();
        return 1;
    }

    printf("Generating Mandelbrot set...\n");
    generateMandelbrotImage();
    printf("Mandelbrot set generated as mandelbrot.ppm\n");

    return 0;
}