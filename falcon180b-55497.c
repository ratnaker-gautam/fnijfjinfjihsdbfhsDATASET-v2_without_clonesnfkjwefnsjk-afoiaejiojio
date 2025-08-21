//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

// Color definitions
#define BLACK 0x000000
#define WHITE 0xFFFFFF
#define RED 0xFF0000
#define GREEN 0x00FF00
#define BLUE 0x0000FF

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

void draw_fractal(double xmin, double xmax, double ymin, double ymax) {
    FILE *fp = fopen("fractal.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    double dx = (xmax - xmin) / WIDTH;
    double dy = (ymax - ymin) / HEIGHT;

    for (int x = 0; x < WIDTH; x++) {
        double cx = xmin + x * dx;
        for (int y = 0; y < HEIGHT; y++) {
            double cy = ymin + y * dy;
            int value = mandelbrot(cx, cy);
            double color_scale = (double)value / MAX_ITERATIONS;

            if (value == MAX_ITERATIONS) {
                fprintf(fp, "%c%c%c", RED>>16, GREEN>>16, BLUE>>16);
            } else {
                fprintf(fp, "%c%c%c", (int)(255 * color_scale)>>16, (int)(255 * color_scale)>>8, (int)(255 * color_scale));
            }
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    draw_fractal(-2, 1, -1.5, 1.5);

    return 0;
}