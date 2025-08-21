//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define MAX_COLOR 256

typedef struct {
    int x, y;
    int color;
} pixel;

void set_pixel(pixel *image, int x, int y, int color) {
    image[y * 640 + x].color = color;
}

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (real * real + imag * imag) <= 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal(pixel *image) {
    double x_min = -2.0, x_max = 1.0;
    double y_min = -1.5, y_max = 1.5;
    double x_step = (x_max - x_min) / 640.0;
    double y_step = (y_max - y_min) / 480.0;

    for (int y = 0; y < 480; y++) {
        for (int x = 0; x < 640; x++) {
            double c_real = x_min + x * x_step;
            double c_imag = y_min + y * y_step;

            int color = mandelbrot(c_real, c_imag) % MAX_COLOR;
            set_pixel(image, x, y, color);
        }
    }
}

int main() {
    pixel image[480 * 640];
    generate_fractal(image);

    FILE *fp = fopen("fractal.bmp", "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        return 1;
    }

    fwrite(&image, 480 * 640 * sizeof(pixel), 1, fp);
    fclose(fp);

    printf("Fractal generated and saved to fractal.bmp.\n");
    return 0;
}