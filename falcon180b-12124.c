//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double real, double imag) {
    double zr = 0, zi = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (zr * zr + zi * zi) < 4) {
        double tmp = zr * zr - zi * zi + real;
        zi = 2 * zr * zi + imag;
        zr = tmp;
        iterations++;
    }

    return iterations;
}

void generate_fractal() {
    double xmin = -2.0, xmax = 1.0;
    double ymin = -1.5, ymax = 1.5;

    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        double yc = ymax - y * (ymax - ymin) / (HEIGHT - 1);

        for (int x = 0; x < WIDTH; x++) {
            double xc = xmin + x * (xmax - xmin) / (WIDTH - 1);
            int value = mandelbrot(xc, yc);

            if (value == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0\n");
            } else {
                double r = (double)value / MAX_ITERATIONS;
                double g = 0.5 - r / 3.0;
                double b = 0.0;

                fprintf(fp, "%d %d %d\n", (int)(r * 255), (int)(g * 255), (int)(b * 255));
            }
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal();

    return 0;
}