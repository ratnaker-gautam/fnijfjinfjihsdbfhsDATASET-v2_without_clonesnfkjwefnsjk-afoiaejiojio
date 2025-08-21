//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

typedef struct {
    int x;
    int y;
} Point;

void init_fractal(int seed) {
    srand(seed);
}

void generate_fractal(int x1, int y1, int x2, int y2, int max_iterations, char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    int width = x2 - x1 + 1;
    int height = y2 - y1 + 1;

    fprintf(fp, "P6\n%d %d\n%d\n", width, height, 255);

    Point p;
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            p.x = x;
            p.y = y;

            int iterations = mandelbrot_iterations(&p, max_iterations);

            int color = iterations % 8 * 32;

            fputc(color, fp);
            fputc(color, fp);
            fputc(color, fp);
        }
    }

    fclose(fp);
}

int mandelbrot_iterations(Point *p, int max_iterations) {
    double real = p->x / (double)WIDTH * 4.0 - 2.0;
    double imag = p->y / (double)HEIGHT * 3.0 - 1.5;

    int iterations = 0;
    while (iterations < max_iterations && pow(real, 2) + pow(imag, 2) < 4.0) {
        double new_real = pow(real, 2) - imag + (double)WIDTH / 1200.0;
        double new_imag = 2.0 * real * imag + (double)HEIGHT / 800.0;

        real = new_real;
        imag = new_imag;

        iterations++;
    }

    return iterations;
}

int main() {
    int seed = time(NULL);
    init_fractal(seed);

    generate_fractal(0, 0, WIDTH - 1, HEIGHT - 1, MAX_ITERATIONS, "mandelbrot.bmp");

    return 0;
}