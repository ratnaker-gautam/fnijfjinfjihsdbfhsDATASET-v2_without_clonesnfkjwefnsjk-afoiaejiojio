//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define COLOR_MAP_SIZE 256

int colorMap[COLOR_MAP_SIZE];

void initColorMap() {
    int i;
    for (i = 0; i < COLOR_MAP_SIZE; i++) {
        colorMap[i] = i * 8;
    }
}

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iter = 0;

    while (iter < MAX_ITER && (real * real + imag * imag) < 4) {
        double tempReal = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = tempReal;
        iter++;
    }

    return iter;
}

void generateFractal() {
    int i, j;
    FILE *fp;

    fp = fopen("fractal.ppm", "wb");

    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, COLOR_MAP_SIZE - 1);

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            double x = (double)j / WIDTH * 3.0 - 2.0;
            double y = (double)i / HEIGHT * 2.0 - 1.0;

            int value = mandelbrot(x, y) % COLOR_MAP_SIZE;

            fprintf(fp, "%c%c%c", (char)(value >> 16 & 0xFF), (char)(value >> 8 & 0xFF), (char)(value & 0xFF));
        }
    }

    fclose(fp);
}

int main() {
    initColorMap();
    generateFractal();

    return 0;
}