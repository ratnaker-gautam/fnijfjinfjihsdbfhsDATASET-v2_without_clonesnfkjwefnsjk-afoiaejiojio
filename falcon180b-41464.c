//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define NUM_COLORS 256

int mandelbrot(int x, int y) {
    double real = x / WIDTH * 3.0;
    double imag = y / HEIGHT * 2.0;
    int iterations = 0;
    double zx = 0, zy = 0;

    while (iterations < MAX_ITERATIONS && zx * zx + zy * zy < 4.0) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations % NUM_COLORS;
}

void generate_mandelbrot(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color = mandelbrot(x, y);
            fprintf(fp, "%d ", color);
        }
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <output_file>\n", argv[0]);
        return 1;
    }

    srand(time(NULL));

    generate_mandelbrot(argv[1]);

    return 0;
}