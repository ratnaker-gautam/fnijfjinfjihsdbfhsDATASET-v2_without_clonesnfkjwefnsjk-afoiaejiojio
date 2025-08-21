//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <string.h>

typedef struct { complex z, c; } point_t;

void mandelbrot(point_t* stack, int depth, int width, int height) {
    point_t* top = stack + depth;

    if (depth <= 0) {
        for (int y = height; y--; ) {
            for (int x = 0; x < width; x++) {
                point_t p = { .c = { x, y } };
                int iter = 0;

                while (iter++ < 1024 && cabs(p.z) < 2.0)
                    p.z = cpow(p.z, 2.0) + p.c;

                putchar(iter > 1023 ? '#' : '.');
            }
            putchar('\n');
        }
        exit(0);
    }

    point_t p = { .z = 0, .c = top->c };
    int iter = 0;

    while (iter++ < 1024 && cabs(p.z) < 2.0)
        p.z = cpow(p.z, 2.0) + p.c;

    if (iter <= 1023) {
        mandelbrot(stack, depth - 1, width / 2, height / 2);
        mandelbrot(stack, depth - 1, width / 2, height / 2);
        mandelbrot(stack, depth - 1, width / 4, height / 4);
        mandelbrot(stack, depth - 1, width / 4, height / 4);
    }

    top->z = p.z;
}

int main() {
    size_t stack_size = 1024 * 1024;
    point_t* stack = malloc(stack_size * sizeof(point_t));
    if (!stack) {
        fprintf(stderr, "Out of memory\n");
        return 1;
    }

    mandelbrot(stack, 16, 640, 480);
}