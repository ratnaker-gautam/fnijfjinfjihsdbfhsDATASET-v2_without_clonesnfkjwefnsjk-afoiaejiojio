//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000
#define F_MIN -2.0
#define F_MAX 1.0
#define ZOOM 1.5

typedef complex double cplx;

void mandelbrot(double real, double imag, int *iter) {
    cplx z = 0;
    cplx c = I * (real + I * imag);

    for (int i = 0; i < MAX_ITER; i++) {
        z = z * z + c;

        if (cabs(z) > 2.0) {
            *iter = i;
            break;
        }
    }
}

int main() {
    FILE *fp;
    int iter, x, y;
    double real, imag, scale;

    fp = fopen("mandelbrot.pgm", "w");

    fprintf(fp, "P5\n%d %d\n255\n", WIDTH, HEIGHT);

    for (y = 0; y < HEIGHT; y++) {
        imag = ((double)y / HEIGHT * (F_MAX - F_MIN) + F_MIN) / ZOOM;

        for (x = 0; x < WIDTH; x++) {
            real = ((double)x / WIDTH * (F_MAX - F_MIN) + F_MIN) / ZOOM;
            mandelbrot(real, imag, &iter);

            scale = (double)iter / MAX_ITER;
            fprintf(fp, "%d ", (int)(255.0 * scale));
        }
        fprintf(fp, "\n");
    }

    fclose(fp);

    return 0;
}