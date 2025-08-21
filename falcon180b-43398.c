//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_ITER 1000

void mandelbrot(int x, int y, int max_iter, int* iterations) {
    double real = (double)x / 800.0;
    double imag = (double)y / 600.0;
    double zx = 0, zy = 0, zx_old = 0, zy_old = 0;
    int iter = 0;

    while (iter < max_iter && (zx * zx + zy * zy) < 4.0) {
        zx_old = zx;
        zy_old = zy;
        zx = zx_old * zx_old - zy_old * zy_old + real;
        zy = 2.0 * zx_old * zy_old + imag;
        iter++;
    }

    *iterations = iter;
}

void generate_fractal(int width, int height, int max_iter) {
    FILE* fp = fopen("fractal.ppm", "wb");
    if (!fp) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", width, height, 255);

    int iterations;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            mandelbrot(x, y, max_iter, &iterations);
            int value = (iterations % 8) * 32;
            fprintf(fp, "%c", value);
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    int width = 800;
    int height = 600;
    int max_iter = MAX_ITER;

    generate_fractal(width, height, max_iter);

    printf("Fractal generated successfully!\n");
    return 0;
}