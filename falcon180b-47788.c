//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 100
#define THRESHOLD 4.0

int mandelbrot(double real, double imag) {
    int iterations = 0;
    double z_real = 0, z_imag = 0;

    while (iterations < MAX_ITERATIONS && z_real * z_real + z_imag * z_imag <= THRESHOLD) {
        double temp_real = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2 * z_real * z_imag + imag;
        z_real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_mandelbrot(double xmin, double xmax, double ymin, double ymax) {
    FILE *fp = fopen("mandelbrot.ppm", "wb");

    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            double real = xmin + (xmax - xmin) * x / (WIDTH - 1);
            double imag = ymin + (ymax - ymin) * y / (HEIGHT - 1);

            int value = mandelbrot(real, imag);
            double color_scale = (double)value / MAX_ITERATIONS;

            fprintf(fp, "%d %d %d ", (int)(255 * color_scale), (int)(255 * color_scale), (int)(255 * color_scale));
        }
    }

    fclose(fp);
}

int main() {
    srand(time(NULL));

    generate_mandelbrot(-2.0, 1.0, -1.5, 1.5);

    return 0;
}