//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    double real = (double)x / WIDTH * 3.0 - 2.0;
    double imag = (double)y / HEIGHT * 2.0 - 1.0;

    int iterations = 0;
    double zx = 0, zy = 0;

    while (iterations < MAX_ITERATIONS && zx * zx + zy * zy < 4) {
        double temp = zx * zx - zy * zy + real;
        zy = 2 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations;
}

int main() {
    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: could not create file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int value = mandelbrot(x, y);
            int color = (value % 8) * 32;

            fprintf(fp, "%c", color);
        }
    }

    fclose(fp);

    printf("Fractal generated successfully!\n");

    return 0;
}