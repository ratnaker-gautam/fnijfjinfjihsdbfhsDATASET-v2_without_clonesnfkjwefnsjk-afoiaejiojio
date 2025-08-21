//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 100

int main() {
    int x, y, iterations;
    double real, imag, tempReal, tempImag;
    double cx = -0.70176; // x coordinate of the Mandelbrot set
    double cy = 0.3842; // y coordinate of the Mandelbrot set
    double dx = 0.0001; // step size in the x direction
    double dy = 0.0001; // step size in the y direction

    FILE *fp = fopen("mandelbrot.ppm", "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            real = cx + (dx * x);
            imag = cy + (dy * y);
            iterations = 0;

            while (iterations < MAX_ITERATIONS && pow(real, 2) + pow(imag, 2) < 4) {
                tempReal = pow(real, 2) - imag + cx;
                tempImag = 2 * real * imag + cy;
                real = tempReal;
                imag = tempImag;
                iterations++;
            }

            if (iterations == MAX_ITERATIONS) {
                fprintf(fp, "0   0   0\n"); // black
            } else {
                int color = (iterations % 8) * 32; // choose a color from the spectrum
                fprintf(fp, "%d  %d  %d\n", color, color, color);
            }
        }
    }

    fclose(fp);

    printf("Fractal image saved as mandelbrot.ppm.\n");

    return 0;
}