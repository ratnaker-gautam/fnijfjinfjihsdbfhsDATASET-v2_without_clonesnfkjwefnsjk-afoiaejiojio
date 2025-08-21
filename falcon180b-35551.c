//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: beginner-friendly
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

void generate_fractal(char *filename) {
    FILE *fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: could not open file '%s'.\n", filename);
        exit(1);
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int value = mandelbrot(x, y);

            unsigned char pixel = (unsigned char)((value % 8) * 32);

            fputc(pixel, fp);
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <output_file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    generate_fractal(filename);

    printf("Fractal generated and saved to file '%s'.\n", filename);

    return 0;
}