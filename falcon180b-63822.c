//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

int mandelbrot(double x, double y) {
    int iter = 0;
    double real, imag;

    real = 0;
    imag = 0;

    while (iter < MAX_ITER && abs(real) <= 2.0 && abs(imag) <= 2.0) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iter++;
    }

    return iter == MAX_ITER? 0 : iter;
}

void draw_fractal(int *pixels, int width, int height) {
    int x, y;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            double real = (double)x / width * 3.5 - 2.5;
            double imag = (double)y / height * 2.0 - 1.0;

            int value = mandelbrot(real, imag);

            if (value == 0) {
                pixels[y * width + x] = 0x000000; // black
            } else {
                int r = value % 8 * 32;
                int g = (value / 8) % 8 * 32;
                int b = (value / 64) % 8 * 32;
                pixels[y * width + x] = 0xff000000 | (r << 16) | (g << 8) | b;
            }
        }
    }
}

int main() {
    int *pixels = malloc(WIDTH * HEIGHT * sizeof(int));
    if (!pixels) {
        printf("Error: Failed to allocate memory.\n");
        return 1;
    }

    draw_fractal(pixels, WIDTH, HEIGHT);

    FILE *fp = fopen("fractal.bmp", "wb");
    if (!fp) {
        printf("Error: Failed to open output file.\n");
        free(pixels);
        return 1;
    }

    fwrite(pixels, sizeof(int), WIDTH * HEIGHT, fp);

    fclose(fp);
    free(pixels);

    printf("Fractal generated successfully!\n");
    return 0;
}