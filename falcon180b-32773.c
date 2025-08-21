//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Claude Shannon
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THRESHOLD 4.0

int mandelbrot(int x, int y) {
    int iterations = 0;
    double real = 0, imag = 0;
    double temp_real, temp_imag;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        temp_real = real * real - imag * imag + x;
        temp_imag = 2 * real * imag + y;
        real = temp_real;
        imag = temp_imag;

        if (real * real + imag * imag > THRESHOLD) {
            iterations = i;
            break;
        }
    }

    return iterations;
}

void generate_fractal(int *pixels) {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int iterations = mandelbrot(x, y);
            int color = iterations % 8;

            pixels[(y * WIDTH) + x] = color;
        }
    }
}

int main(int argc, char *argv[]) {
    int *pixels = malloc(WIDTH * HEIGHT * sizeof(int));

    generate_fractal(pixels);

    FILE *fp = fopen("fractal.ppm", "wb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        fprintf(fp, "%d ", pixels[i]);
    }

    fclose(fp);

    free(pixels);

    return 0;
}