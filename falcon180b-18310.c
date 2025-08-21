//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THRESHOLD 4

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = x / WIDTH * 3.5 - 2.5;
    double imag = y / HEIGHT * 2 - 1;
    double zx, zy;

    zx = zy = 0;

    while (iterations < MAX_ITERATIONS && (zx * zx + zy * zy) < THRESHOLD) {
        double temp = zx * zx - zy * zy + real;
        zy = 2 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations;
}

void fractal(void) {
    FILE *fp;
    int x, y, iterations;

    fp = fopen("fractal.pbm", "wb");

    if (fp == NULL) {
        printf("Error: Could not create fractal.pbm\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            iterations = mandelbrot(x, y);
            if (iterations == MAX_ITERATIONS) {
                fprintf(fp, "0 0 0\n");
            } else {
                fprintf(fp, "%d %d %d\n", iterations % 8, iterations % 8, iterations % 8);
            }
        }
    }

    fclose(fp);
}

int main(void) {
    fractal();

    return 0;
}