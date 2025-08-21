//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THRESHOLD 4.0

int mandelbrot(double x, double y) {
    int iter = 0;
    double real = 0.0;
    double imag = 0.0;

    while (iter < MAX_ITERATIONS && fabs(real) + fabs(imag) < THRESHOLD) {
        double temp_real = real * real - imag * imag + x;
        imag = 2.0 * real * imag + y;
        real = temp_real;
        ++iter;
    }

    return iter;
}

void draw_mandelbrot(double xmin, double xmax, double ymin, double ymax) {
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    double dx = (xmax - xmin) / WIDTH;
    double dy = (ymax - ymin) / HEIGHT;

    for (int x = 0; x < WIDTH; ++x) {
        double cx = xmin + x * dx;
        for (int y = 0; y < HEIGHT; ++y) {
            double cy = ymin + y * dy;
            int value = mandelbrot(cx, cy);
            fprintf(fp, "%c%c%c", value % 8 + 48, value % 16 % 8 + 48, value % 32 % 16 + 48);
        }
    }

    fclose(fp);
}

int main() {
    draw_mandelbrot(-2.0, 1.0, -1.5, 1.5);
    printf("Fractal generated and saved as mandelbrot.ppm.\n");
    return 0;
}