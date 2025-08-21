//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_MAX 255

int mandelbrot(int x, int y, int max_iterations) {
    double real = (double)x / WIDTH * 3.0 - 2.0;
    double imag = (double)y / HEIGHT * 2.0 - 1.0;
    double zx = 0, zy = 0;
    int iterations = 0;

    while (iterations < max_iterations && (zx * zx + zy * zy) < 4.0) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    return iterations % COLOR_MAX;
}

void generate_fractal(char* filename) {
    FILE* fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, COLOR_MAX);

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            int color = mandelbrot(x, y, MAX_ITERATIONS);
            fprintf(fp, "%d ", color);
        }
    }

    fclose(fp);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <output_file>\n", argv[0]);
        exit(1);
    }

    srand(time(NULL));
    generate_fractal(argv[1]);

    return 0;
}