//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_WIDTH 800
#define MAX_HEIGHT 600
#define MAX_ITER 1000
#define ZOOM 1.05

typedef struct {
    double real;
    double imag;
} Complex;

void fractal(int width, int height, int max_iter, double zoom, double xmin, double xmax, double ymin, double ymax) {
    int iter = 0;
    Complex z = {0, 0};
    Complex c = {-0.70176, 0.3842};

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            double real = xmin + (x * (xmax - xmin) / (double)width);
            double imag = ymin + (y * (ymax - ymin) / (double)height);

            z.real = real;
            z.imag = imag;

            for (iter = 0; iter < max_iter; iter++) {
                Complex temp = {0, 0};
                temp.real = z.real * z.real - z.imag * z.imag + c.real;
                temp.imag = 2 * z.real * z.imag + c.imag;

                z.real = temp.real;
                z.imag = temp.imag;

                if (z.real * z.real + z.imag * z.imag > 4) {
                    break;
                }
            }

            double color = iter / (double)max_iter;
            int r = (int)(255 * color);
            int g = (int)(255 * (1 - color));
            int b = 0;

            printf("\033[38;2;%d;%d;%dm ", r, g, b);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int width = MAX_WIDTH;
    int height = MAX_HEIGHT;

    double xmin = -2;
    double xmax = 1;
    double ymin = -1.5;
    double ymax = 1.5;

    fractal(width, height, MAX_ITER, ZOOM, xmin, xmax, ymin, ymax);

    return 0;
}