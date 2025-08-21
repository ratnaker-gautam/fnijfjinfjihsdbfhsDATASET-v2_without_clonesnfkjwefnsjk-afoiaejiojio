//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    double zx = 0, zy = 0, temp;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (zx*zx + zy*zy) < 4) {
        temp = zx*zx - zy*zy + x;
        zy = 2*zx*zy + y;
        zx = temp;
        iterations++;
    }

    return iterations;
}

void generate_fractal(double min_x, double max_x, double min_y, double max_y) {
    FILE *fp;
    int x, y;

    fp = fopen("fractal.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (y = HEIGHT - 1; y >= 0; y--) {
        for (x = 0; x < WIDTH; x++) {
            double cx = min_x + (max_x - min_x) * x / WIDTH;
            double cy = min_y + (max_y - min_y) * y / HEIGHT;

            int color = mandelbrot(cx, cy);

            fprintf(fp, "%c%c%c", (color >> 16) & 0xff, (color >> 8) & 0xff, color & 0xff);
        }
    }

    fclose(fp);
}

int main() {
    double min_x = -2.0, max_x = 1.0;
    double min_y = -1.5, max_y = 1.5;

    generate_fractal(min_x, max_x, min_y, max_y);

    return 0;
}