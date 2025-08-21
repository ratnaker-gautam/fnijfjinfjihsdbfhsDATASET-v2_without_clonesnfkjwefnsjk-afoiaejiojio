//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THRESHOLD 4.0

int mandelbrot(double x, double y) {
    double real = 0.0;
    double imag = 0.0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && abs(real) + abs(imag) < THRESHOLD) {
        double temp_real = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void draw_fractal(FILE *file) {
    double xmin = -2.0;
    double xmax = 1.0;
    double ymin = -1.5;
    double ymax = 1.5;
    double x, y;
    int xpos, ypos;

    fprintf(file, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (ypos = HEIGHT - 1; ypos >= 0; ypos--) {
        y = ymin + (ymax - ymin) * (double)ypos / (double)HEIGHT;

        for (xpos = 0; xpos < WIDTH; xpos++) {
            x = xmin + (xmax - xmin) * (double)xpos / (double)WIDTH;

            int color = mandelbrot(x, y);
            fprintf(file, "%d ", color);
        }
    }
}

int main() {
    FILE *file = fopen("fractal.ppm", "wb");

    if (file == NULL) {
        printf("Error: Could not create file.\n");
        return 1;
    }

    draw_fractal(file);

    fclose(file);
    printf("Fractal saved to fractal.ppm.\n");

    return 0;
}