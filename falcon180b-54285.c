//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: calm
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
        double temp = zr * zr - zi * zi + real;
        zi = 2 * zr * zi + imag;
        zr = temp;
        iterations++;
    }

    return iterations;
}

void generate_fractal(double xmin, double xmax, double ymin, double ymax) {
    FILE *fp = fopen("fractal.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        double yc = (ymax - ymin) * y / (HEIGHT - 1) + ymin;

        for (int x = 0; x < WIDTH; x++) {
            double xc = (xmax - xmin) * x / (WIDTH - 1) + xmin;

            int iterations = mandelbrot(xc, yc);

            double color_scale = (double)iterations / MAX_ITERATIONS;

            int r = (int)(255 * color_scale);
            int g = (int)(255 * color_scale);
            int b = (int)(255 * color_scale);

            fprintf(fp, "%c%c%c", r, g, b);
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal(-2, 1, -1.5, 1.5);

    return 0;
}