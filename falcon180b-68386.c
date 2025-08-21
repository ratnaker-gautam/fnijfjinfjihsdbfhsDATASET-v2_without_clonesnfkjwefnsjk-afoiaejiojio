//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 1000
#define HEIGHT 1000
#define MAX_ITER 1000

// Function to calculate Mandelbrot set
int mandelbrot(double x, double y) {
    int iter = 0;
    double real = 0, imag = 0;
    while (iter < MAX_ITER && (real*real + imag*imag) < 4) {
        double temp_real = real*real - imag*imag + x;
        imag = 2*real*imag + y;
        real = temp_real;
        iter++;
    }
    return iter;
}

int main() {
    srand(time(NULL));
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);

    double xmin = -2.0, ymin = -1.5, xmax = 0.8, ymax = 1.5;
    double dx = (xmax - xmin) / WIDTH;
    double dy = (ymax - ymin) / HEIGHT;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            double x = xmin + j*dx;
            double y = ymin + i*dy;

            int color = mandelbrot(x, y);
            int r = color % 8 * 32;
            int g = (color / 8) % 8 * 32;
            int b = (color / 64) * 32;

            fprintf(fp, "%c%c%c", r, g, b);
        }
    }

    fclose(fp);
    printf("Mandelbrot set saved as mandelbrot.ppm\n");

    return 0;
}