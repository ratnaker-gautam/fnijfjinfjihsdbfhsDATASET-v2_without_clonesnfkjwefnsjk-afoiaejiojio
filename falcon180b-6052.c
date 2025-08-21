//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_MAP_SIZE 256

int color_map[COLOR_MAP_SIZE][3];

void init_color_map() {
    int i;
    for (i = 0; i < COLOR_MAP_SIZE; i++) {
        int r = (int) (255 * (double) i / COLOR_MAP_SIZE);
        int g = 0;
        int b = 0;
        color_map[i][0] = r;
        color_map[i][1] = g;
        color_map[i][2] = b;
    }
}

int mandelbrot(double real, double imag) {
    int iterations = 0;
    double z_real = 0;
    double z_imag = 0;

    while (iterations < MAX_ITERATIONS && z_real * z_real + z_imag * z_imag < 4) {
        double temp_real = z_real * z_real - z_imag * z_imag + real;
        z_imag = 2 * z_real * z_imag + imag;
        z_real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal() {
    int i, j;
    FILE *fp = fopen("fractal.ppm", "wb");

    if (fp == NULL) {
        printf("Error: Could not open output file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (i = 0; i < HEIGHT; i++) {
        double y = (double) i / HEIGHT * 3.0 - 2.0;
        for (j = 0; j < WIDTH; j++) {
            double x = (double) j / WIDTH * 2.0 - 1.0;
            int value = mandelbrot(x, y);
            int r = (int) (255 * (double) value / MAX_ITERATIONS);
            int g = 0;
            int b = 0;
            fprintf(fp, "%c%c%c", r, g, b);
        }
    }

    fclose(fp);
}

int main() {
    init_color_map();
    generate_fractal();

    return 0;
}