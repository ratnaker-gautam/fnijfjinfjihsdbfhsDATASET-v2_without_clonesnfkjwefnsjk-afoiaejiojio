//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <complex.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define THRESHOLD 4.0

typedef struct {
    double x, y;
} Point;

typedef struct {
    int x, y;
} Pixel;

void fractal(double complex z, double complex c, int iter) {
    if (iter == MAX_ITER) {
        return;
    }

    double complex z2 = pow(z, 2) + c;
    z = z2;

    iter++;
    fractal(z, c, iter);
}

void mandelbrot(double x, double y, double complex z) {
    double complex c = -0.70176 + 0.3842 * (x / WIDTH);
    fractal(z, c, 0);
}

void render(double x, double y) {
    double complex z = 0;
    double complex c = -0.70176 + 0.3842 * (x / WIDTH);
    int iter = 0;

    while (cabs(z) <= THRESHOLD && iter < MAX_ITER) {
        z = pow(z, 2) + c;
        iter++;
    }

    if (iter == MAX_ITER) {
        printf("%.0f,%.0f:%.0f\n", x, y, iter);
    }
}

int main() {
    srand(time(NULL));

    FILE *fp = fopen("mandelbrot.ppm", "wb");
    fprintf(fp, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, 255);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double real = (x - WIDTH / 2) / (WIDTH / 2);
            double imag = (y - HEIGHT / 2) / (HEIGHT / 2);

            mandelbrot(real, imag, 0);
        }
    }

    fclose(fp);

    return 0;
}