//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(int x, int y) {
    double real = (double)x / WIDTH * 4.0 - 2.0;
    double imag = (double)y / HEIGHT * 3.0 - 1.5;
    int iterations = 0;
    double zx = 0, zy = 0;

    while (iterations < MAX_ITERATIONS && zx * zx + zy * zy < 4.0) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations;
}

void generate_fractal() {
    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_ITERATIONS);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int value = mandelbrot(x, y);
            int red = value % 8;
            int green = (value >> 3) % 8;
            int blue = (value >> 6) % 8;

            fprintf(fp, "%c%c%c", red, green, blue);
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    generate_fractal();

    printf("Fractal generated successfully!\n");

    return 0;
}