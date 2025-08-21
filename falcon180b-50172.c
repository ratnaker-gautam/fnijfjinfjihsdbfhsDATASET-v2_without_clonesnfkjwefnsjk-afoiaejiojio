//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imag = 0;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        real = real*real - imag*imag + x;
        imag = 2*real*imag + y;
        if (real*real + imag*imag > 4) {
            break;
        }
        iterations++;
    }

    return iterations;
}

void generate_fractal(int* pixels, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double real = (double)x / width * 3.5 - 2.5;
            double imag = (double)y / height * 2 - 1;
            int iterations = mandelbrot(real, imag);
            int color = (iterations % 8) * 32;

            pixels[y * width + x] = color;
        }
    }
}

int main() {
    int* pixels = malloc(WIDTH * HEIGHT * sizeof(int));
    if (!pixels) {
        printf("Error: Could not allocate memory.\n");
        return 1;
    }

    generate_fractal(pixels, WIDTH, HEIGHT);

    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%d ", pixels[y * WIDTH + x]);
        }
    }

    free(pixels);

    return 0;
}