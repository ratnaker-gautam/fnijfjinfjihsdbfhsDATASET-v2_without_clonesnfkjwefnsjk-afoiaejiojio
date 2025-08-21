//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: curious
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    unsigned char r, g, b;
} Color;

Color getColor(int iterations) {
    Color c;
    if (iterations == MAX_ITER) {
        c.r = c.g = c.b = 0; // black for points in the set
    } else {
        c.r = (iterations * 9) % 256;       // map the iterations to a color spectrum
        c.g = (iterations * 6) % 256;
        c.b = (iterations * 3) % 256;
    }
    return c;
}

void generateMandelbrot(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error creating file");
        return;
    }

    fprintf(file, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    double minReal = -2.0, maxReal = 1.0;
    double minImaginary = -1.5, maxImaginary = 1.5;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = minReal + (x / (double)WIDTH) * (maxReal - minReal);
            double imaginary = minImaginary + (y / (double)HEIGHT) * (maxImaginary - minImaginary);

            double zReal = 0, zImaginary = 0;
            int iterations = 0;

            while (zReal * zReal + zImaginary * zImaginary <= 4 && iterations < MAX_ITER) {
                double tempReal = zReal * zReal - zImaginary * zImaginary + real;
                zImaginary = 2 * zReal * zImaginary + imaginary;
                zReal = tempReal;
                iterations++;
            }

            Color color = getColor(iterations);
            fprintf(file, "%d %d %d ", color.r, color.g, color.b);
        }
        fprintf(file, "\n");
    }

    fclose(file);
}

int main() {
    printf("A curious journey into the fractals of the Mandelbrot Set!\n");
    printf("Generating the fractal, hold onto your hats!\n");

    generateMandelbrot("mandelbrot.ppm");

    printf("The fractal has been generated as 'mandelbrot.ppm'.\n");
    printf("You may view it using any image viewer that supports PPM format!\n");

    return 0;
}