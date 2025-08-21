//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 200
#define COLOR_COUNT 256

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imag = 0;

    for (int i = 0; i < MAX_ITERATIONS && iterations == 0 && abs(real) <= 2 && abs(imag) <= 2; i++) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;

        if (abs(real) > 2 || abs(imag) > 2) {
            iterations = i;
        }
    }

    return iterations % COLOR_COUNT;
}

void generate_pixel_art(char* filename, int width, int height, int max_iterations) {
    FILE* fp = fopen(filename, "wb");

    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", width, height, max_iterations);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int value = mandelbrot(x / (double)width * 4 - 2, y / (double)height * 3 - 1.5);

            fprintf(fp, "%d ", value);
        }
    }

    fclose(fp);
}

int main() {
    generate_pixel_art("mandelbrot.png", WIDTH, HEIGHT, MAX_ITERATIONS);

    return 0;
}