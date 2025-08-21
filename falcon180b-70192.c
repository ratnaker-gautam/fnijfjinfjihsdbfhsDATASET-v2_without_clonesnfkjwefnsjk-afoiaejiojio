//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: excited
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

void generate_fractal(double minx, double maxx, double miny, double maxy) {
    FILE *fp = fopen("fractal.ppm", "wb");
    if (fp == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        double ymin = miny + (maxy - miny) * y / HEIGHT;
        for (int x = 0; x < WIDTH; x++) {
            double xmin = minx + (maxx - minx) * x / WIDTH;
            int iterations = mandelbrot(xmin, ymin);
            double color = iterations / (double)MAX_ITERATIONS;

            fprintf(fp, "%c%c%c", (int)(255 * color), (int)(255 * color), (int)(255 * color));
        }
    }

    fclose(fp);
}

int main() {
    double minx = -2, maxx = 1, miny = -1.5, maxy = 1.5;
    generate_fractal(minx, maxx, miny, maxy);

    return 0;
}