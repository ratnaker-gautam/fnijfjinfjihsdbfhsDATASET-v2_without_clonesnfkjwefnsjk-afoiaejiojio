//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iter = 0;

    while (iter < MAX_ITER && real * real + imag * imag <= 4) {
        double tmp = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = tmp;
        iter++;
    }

    if (iter == MAX_ITER) {
        return 0;
    } else {
        return iter;
    }
}

void generate_image(char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            double cx = (double)x / WIDTH * 3.0 - 2.0;
            double cy = (double)y / HEIGHT * 2.0 - 1.0;
            int color = mandelbrot(cx, cy);

            if (color == 0) {
                fprintf(fp, "0 0 0\n");
            } else {
                int r = (int)(255 * color / MAX_ITER);
                int g = (int)(255 * (MAX_ITER - color) / MAX_ITER);
                int b = 0;
                fprintf(fp, "%d %d %d\n", r, g, b);
            }
        }
    }

    fclose(fp);
}

int main() {
    generate_image("mandelbrot.ppm");
    return 0;
}