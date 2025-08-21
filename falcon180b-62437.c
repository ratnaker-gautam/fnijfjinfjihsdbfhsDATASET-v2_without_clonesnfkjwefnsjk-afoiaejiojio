//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

int mandelbrot(double real, double imag) {
    int iter = 0;
    double zr = 0, zi = 0;

    while (iter < MAX_ITER && (zr * zr + zi * zi) < 4) {
        double tmp = zr * zr - zi * zi + real;
        zi = 2 * zr * zi + imag;
        zr = tmp;
        iter++;
    }

    return iter;
}

void generate_fractal(double xmin, double xmax, double ymin, double ymax) {
    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_real = xmin + (xmax - xmin) * x / (WIDTH - 1);
            double c_imag = ymin + (ymax - ymin) * y / (HEIGHT - 1);

            int value = mandelbrot(c_real, c_imag);

            if (value == MAX_ITER) {
                fprintf(fp, "0 0 0\n");
            } else {
                int r = value % 8;
                int g = (value / 8) % 8;
                int b = ((value / 64) % 8) * 8;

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