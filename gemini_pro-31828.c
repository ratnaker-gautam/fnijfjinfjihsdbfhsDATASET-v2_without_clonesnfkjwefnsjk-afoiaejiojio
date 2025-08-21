//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

#define MAX_ITER 256

typedef struct {
    double real;
    double imag;
} complex_t;

void mandelbrot(complex_t c, int *iter) {
    complex_t z;
    z.real = 0.0;
    z.imag = 0.0;

    for (*iter = 0; *iter < MAX_ITER; (*iter)++) {
        double tempr = z.real * z.real - z.imag * z.imag + c.real;
        z.imag = 2 * z.real * z.imag + c.imag;
        z.real = tempr;

        if (z.real * z.real + z.imag * z.imag > 4.0) {
            break;
        }
    }
}

int main() {
    FILE *fp = fopen("mandelbrot.ppm", "wb");
    fprintf(fp, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double cx = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double cy = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;

            complex_t c;
            c.real = cx;
            c.imag = cy;

            int iter;
            mandelbrot(c, &iter);

            int color = 255 * iter / MAX_ITER;

            fprintf(fp, "%d %d %d ", color, color, color);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);

    return 0;
}