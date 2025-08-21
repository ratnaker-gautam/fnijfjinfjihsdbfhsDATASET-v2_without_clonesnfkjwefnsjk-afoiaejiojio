//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000
#define COLOR_THRESHOLD 4

int mandelbrot(double real, double imag) {
    double zr = 0, zi = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (zr * zr + zi * zi) < COLOR_THRESHOLD) {
        double temp = zr * zr - zi * zi + real;
        zi = 2 * zr * zi + imag;
        zr = temp;
        iterations++;
    }

    return iterations;
}

void generate_fractal(double xmin, double xmax, double ymin, double ymax) {
    FILE *fp = fopen("fractal.ppm", "w");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_real = xmin + (xmax - xmin) * x / (WIDTH - 1);
            double c_imag = ymin + (ymax - ymin) * y / (HEIGHT - 1);

            int color = mandelbrot(c_real, c_imag);

            if (color == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0\n");
            } else {
                int r = color % 8;
                int g = (color / 8) % 8;
                int b = (color / 64) % 8;

                fprintf(fp, "%d %d %d\n", r, g, b);
            }
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal(-2.0, 1.0, -1.5, 1.5);

    return 0;
}