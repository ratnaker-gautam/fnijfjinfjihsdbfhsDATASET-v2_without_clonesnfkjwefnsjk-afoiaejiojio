//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point min;
    Point max;
} Bounds;

void fractal(int x, int y, int iterations, double (*mandelbrot)(double, double)) {
    if (iterations == 0) {
        printf(".");
    } else {
        double cx = (x - WIDTH / 2) / (WIDTH / 4) + 1;
        double cy = (y - HEIGHT / 2) / (HEIGHT / 4) + 1;
        double zx = 0;
        double zy = 0;
        int i;

        for (i = 0; i < MAX_ITERATIONS; i++) {
            double zx_new = zx * zx - zy * zy + cx;
            zy = 2 * zx * zy + cy;
            zx = zx_new;

            if (zx * zx + zy * zy > 4) {
                break;
            }
        }

        if (i == MAX_ITERATIONS) {
            printf("X");
        } else {
            double color = (double) i / MAX_ITERATIONS;
            printf("\033[38;2;%d;%d;%dm ", (int) (color * 255), (int) (color * 255), (int) (color * 255));
        }
    }
}

double mandelbrot(double x, double y) {
    return x * x + y * y;
}

int main() {
    printf("\033[2J"); // clear screen

    Bounds bounds;
    bounds.min.x = -2;
    bounds.min.y = -1.5;
    bounds.max.x = 1;
    bounds.max.y = 1.5;

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            double cx = (x - WIDTH / 2) / (WIDTH / 4) + 1;
            double cy = (y - HEIGHT / 2) / (HEIGHT / 4) + 1;

            if (cx >= bounds.min.x && cx <= bounds.max.x && cy >= bounds.min.y && cy <= bounds.max.y) {
                fractal(x, y, MAX_ITERATIONS, mandelbrot);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}