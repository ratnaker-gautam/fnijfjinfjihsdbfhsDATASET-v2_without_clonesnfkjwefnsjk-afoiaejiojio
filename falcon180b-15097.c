//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define THRESHOLD 2.0

int mandelbrot(int x, int y, int max_iter) {
    int iter = 0;
    double real = 0.0, imag = 0.0;
    double temp_real, temp_imag;

    for (iter = 0; iter < max_iter; iter++) {
        temp_real = real;
        temp_imag = imag;
        real = temp_real * temp_real - imag * imag + x;
        imag = 2.0 * temp_real * imag + y;

        if (real * real + imag * imag > THRESHOLD) {
            return iter;
        }
    }

    return max_iter;
}

void generate_fractal(int *pixels, int width, int height) {
    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            int value = mandelbrot(x, y, MAX_ITER);
            pixels[(y * width) + x] = value;
        }
    }
}

int main() {
    int *pixels = (int *)malloc(WIDTH * HEIGHT * sizeof(int));
    generate_fractal(pixels, WIDTH, HEIGHT);

    FILE *fp = fopen("mandelbrot.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        fprintf(fp, "%d ", pixels[i]);
    }

    fclose(fp);
    free(pixels);
    return 0;
}