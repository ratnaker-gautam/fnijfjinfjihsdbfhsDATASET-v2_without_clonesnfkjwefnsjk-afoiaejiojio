//Code Llama-13B DATASET v1.0 Category: Fractal Generation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.1415926535897932384626433832795
#define MAX_ITER 1000
#define MAX_COLOR 255

typedef struct {
    double x;
    double y;
} complex;

complex c_add(complex a, complex b) {
    complex c;
    c.x = a.x + b.x;
    c.y = a.y + b.y;
    return c;
}

complex c_mul(complex a, complex b) {
    complex c;
    c.x = a.x * b.x - a.y * b.y;
    c.y = a.x * b.y + a.y * b.x;
    return c;
}

double c_abs(complex a) {
    return sqrt(a.x * a.x + a.y * a.y);
}

int c_iterate(complex z, complex c) {
    complex z_new;
    int iter = 0;
    while (c_abs(z) <= 2 && iter < MAX_ITER) {
        z_new = c_add(c_mul(z, z), c);
        z = z_new;
        iter++;
    }
    return iter;
}

void c_draw_pixel(int x, int y, int iter) {
    double norm = (double)iter / MAX_ITER;
    int color = (int)(255 * norm);
    printf("\x1b[48;2;%d;%d;%dm ", color, color, color);
}

int main() {
    int i, j;
    complex z, c;

    srand(time(NULL));

    for (i = 0; i < 500; i++) {
        for (j = 0; j < 500; j++) {
            z.x = (double)(i - 250) / 50;
            z.y = (double)(j - 250) / 50;
            c.x = (double)(rand() % 1000 - 500) / 100;
            c.y = (double)(rand() % 1000 - 500) / 100;
            c_draw_pixel(i, j, c_iterate(z, c));
        }
        printf("\n");
    }

    return 0;
}