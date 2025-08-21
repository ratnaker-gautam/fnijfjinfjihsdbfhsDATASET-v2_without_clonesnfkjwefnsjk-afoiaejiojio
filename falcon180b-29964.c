//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: detailed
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
    FILE *fp = fopen("mandelbrot.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        double yc = ymax - y * (ymax - ymin) / HEIGHT;

        for (int x = 0; x < WIDTH; x++) {
            double xc = xmin + x * (xmax - xmin) / WIDTH;
            int value = mandelbrot(xc, yc);

            if (value == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0\n");
            } else {
                int red = value % 8 * 32;
                int green = value % 16 * 16;
                int blue = value % 32 * 8;

                fprintf(fp, "%d %d %d\n", red, green, blue);
            }
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal(-2.0, 1.0, -1.5, 1.5);

    return 0;
}