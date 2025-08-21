//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double real;
    double imag;
} complex_t;

typedef struct {
    int x;
    int y;
} point_t;

double distance(complex_t c1, complex_t c2) {
    return sqrt((c1.real - c2.real) * (c1.real - c2.real) + (c1.imag - c2.imag) * (c1.imag - c2.imag));
}

point_t complex_to_point(complex_t c) {
    point_t p;
    p.x = (int) ((c.real - -2.0) / 3.0 * WIDTH);
    p.y = (int) ((c.imag - -1.0) / 2.0 * HEIGHT);
    return p;
}

int main() {
    FILE *f = fopen("fractal.ppm", "w");
    fprintf(f, "P3\n%d %d\n255\n", WIDTH, HEIGHT);

    complex_t c, z;
    point_t p;
    int i, j, iterations;
    double d;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            c.real = -2.0 + (3.0 * i) / WIDTH;
            c.imag = -1.0 + (2.0 * j) / HEIGHT;
            z.real = 0.0;
            z.imag = 0.0;
            iterations = 0;

            while (iterations < 255 && distance(z, c) < 2.0) {
                z.real = z.real * z.real - z.imag * z.imag + c.real;
                z.imag = 2.0 * z.real * z.imag + c.imag;
                iterations++;
            }

            p = complex_to_point(z);
            fprintf(f, "%d %d %d ", iterations, iterations, iterations);
        }
    }

    fclose(f);

    return 0;
}