//Falcon2-11B DATASET v1.0 Category: Fractal Generation ; Style: random
#include <stdio.h>
#include <math.h>

#define MAX_ITERATIONS 50
#define MIN_X -2.0
#define MAX_X 2.0
#define MIN_Y -2.0
#define MAX_Y 2.0

int main() {
    int iterations = 0;
    double x, y, x0, y0, x_step, y_step, a, b, c, d, e, f, g, h, i, j, k, l, m, n;
    double x_coord[MAX_ITERATIONS];
    double y_coord[MAX_ITERATIONS];

    while (iterations < MAX_ITERATIONS) {
        x = x0;
        y = y0;

        x_step = (MAX_X - MIN_X) / (double) MAX_ITERATIONS;
        y_step = (MAX_Y - MIN_Y) / (double) MAX_ITERATIONS;

        a = (x - MIN_X) * x_step;
        b = (y - MIN_Y) * y_step;

        c = a * a - b * b;
        d = 2 * a * b;
        e = a * a + b * b;

        if (e > 4) {
            f = sqrt(e) - 1;
            g = (2 * a) / f;
            h = (2 * b) / f;
            i = (c - f * f) / (2 * f);
            j = (d - h * i) / f;
            k = (h + i) / 2;
            l = (h - i) / 2;
            m = j * k;
            n = j * l;
            x_coord[iterations] = MIN_X + x_step * (k + m);
            y_coord[iterations] = MIN_Y + y_step * (k + n);
        } else {
            x_coord[iterations] = x;
            y_coord[iterations] = y;
        }

        x0 = x_coord[iterations];
        y0 = y_coord[iterations];

        iterations++;
    }

    printf("Fractal generation complete.\n");

    return 0;
}