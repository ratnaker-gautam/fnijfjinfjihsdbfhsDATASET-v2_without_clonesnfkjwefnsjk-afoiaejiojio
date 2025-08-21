//MISTRAL-7B DATASET v1.0 Category: Fractal Generation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#define WIDTH 512
#define HEIGHT 512
#define MAX_ITER 1000
typedef struct {
    double x, y;
} point_t;

void julia(point_t c, int depth, int *iter) {
    point_t z;
    double x_real, y_real, x_imag, y_imag, temp;

    x_real = c.x;
    y_real = c.y;

    z.x = 0;
    z.y = 0;

    *iter = 0;

    while (x_real * x_real + y_real * y_real < 4 && *iter < MAX_ITER) {
        temp = x_real * x_real - y_real * y_real + x_real;
        y_imag = 2 * x_real * y_real + y_real;
        x_real = temp;
        y_real = y_imag;

        z.x = x_real;
        z.y = y_real;

        if (depth) {
            julia(z, depth - 1, iter);
        } else {
            putchar(iter > MAX_ITER / 2 ? '.' : '*');
        }
    }

    if (depth) {
        putchar('\n');
        julia(c, depth - 1, iter);
    }
}

int main() {
    int i, j, iter;
    point_t c;

    c.x = 0.27015;
    c.y = 0.08538;

    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            iter = 0;
            julia((point_t){j + 0.5, i + 0.5}, 4, &iter);
        }
        putchar('\n');
    }

    return EXIT_SUCCESS;
}