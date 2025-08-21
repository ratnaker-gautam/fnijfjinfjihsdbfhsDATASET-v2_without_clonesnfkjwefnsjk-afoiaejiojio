//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Ken Thompson
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <complex.h>

#define WIDTH 800
#define HEIGHT 600

static double scale_x, scale_y;

static void
mandelbrot(complex double c, int max_iter) {
    complex double z = 0;
    int i;
    for (i = 0; i < max_iter; i++) {
        z = z * z + c;
        if (cabs(z) > 2)
            return;
    }
    putchar('#');
}

static void
julia(complex double c, int max_iter) {
    complex double z = 0;
    int i;
    for (i = 0; i < max_iter; i++) {
        z = z * z + c;
        if (cabs(z) > 2)
            return;
    }
    putchar('*');
}

int
main(int argc, char **argv) {
    int x, y;
    double cx, cy;

    if (argc < 4) {
        fprintf(stderr, "Usage: %s cx cy max_iter\n", argv[0]);
        exit(1);
    }

    cx = atof(argv[1]);
    cy = atof(argv[2]);
    int max_iter = atoi(argv[3]);

    scale_x = 3.0 / WIDTH;
    scale_y = 2.0 / HEIGHT;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            complex double c = cx + (x - WIDTH / 2) * scale_x + I * (cy + (y - HEIGHT / 2) * scale_y);
            mandelbrot(c, max_iter);
        }
        putchar('\n');
    }

    return 0;
}