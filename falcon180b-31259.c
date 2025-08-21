//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THRESHOLD 4.0

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0.0, imaginary = 0.0;
    double zx, zy;

    zx = (double) x / WIDTH * 3.0 - 2.0;
    zy = (double) y / HEIGHT * 2.0 - 1.0;

    for (iterations = 0; iterations < MAX_ITERATIONS && zx * zx + zy * zy < THRESHOLD; ++iterations) {
        double temp = zx * zx - zy * zy + zx;
        zy = 2.0 * zx * zy + zy;
        zx = temp;
    }

    return iterations;
}

void generate_fractal(void) {
    int x, y;
    FILE *fp;

    fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: Unable to open output file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            int value = mandelbrot(x, y);

            if (value == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0 ");  // Black
            } else {
                int red = (int) (255.0 * ((double) value / MAX_ITERATIONS));
                int green = (int) (255.0 * ((double) value / MAX_ITERATIONS));
                int blue = (int) (255.0 * ((double) value / MAX_ITERATIONS));

                fprintf(fp, "%d %d %d ", red, green, blue);
            }
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    generate_fractal();

    return 0;
}