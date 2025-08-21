//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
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

void generate_fractal(double min_x, double max_x, double min_y, double max_y) {
    FILE *fp = fopen("fractal.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        double y_ratio = (y - HEIGHT / 2) / (HEIGHT / 2);
        double x_min = min_x + (max_x - min_x) * y_ratio;
        double x_max = min_x + (max_x - min_x) * (y_ratio + 1);

        for (int x = 0; x < WIDTH; x++) {
            double x_ratio = (x - WIDTH / 2) / (WIDTH / 2);
            double c_real = x_min + (x_max - x_min) * x_ratio;
            double c_imag = min_y + (max_y - min_y) * y_ratio;

            int color = mandelbrot(c_real, c_imag);

            fprintf(fp, "%c%c%c", (color >> 16) & 0xFF, (color >> 8) & 0xFF, color & 0xFF);
        }
    }

    fclose(fp);
}

int main() {
    generate_fractal(-2, 1, -1.5, 1.5);

    return 0;
}