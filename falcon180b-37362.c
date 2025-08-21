//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define COLOR_COUNT 100
#define PI 3.14159265358979323846

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

void init_random_seed() {
    srand(time(NULL));
}

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

double rand_double() {
    return rand() / (double)RAND_MAX;
}

Color rand_color() {
    Color c;
    c.r = rand_int(0, 255);
    c.g = rand_int(0, 255);
    c.b = rand_int(0, 255);
    return c;
}

void draw_pixel(int x, int y, Color c) {
    printf("#%02X%02X%02X\n", c.r, c.g, c.b);
}

int mandelbrot(double x, double y) {
    double zx = 0, zy = 0, temp;
    int iter = 0;

    while (iter < MAX_ITER && zx * zx + zy * zy < 4) {
        temp = zx * zx - zy * zy + x;
        zy = 2 * zx * zy + y;
        zx = temp;
        iter++;
    }

    return iter;
}

void generate_fractal() {
    Point p;
    Color c;
    int x, y, iter;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            p.x = (double)x / WIDTH * 3.5 - 2.5;
            p.y = (double)y / HEIGHT * 2 - 1;

            iter = mandelbrot(p.x, p.y);
            c = rand_color();

            draw_pixel(x, y, c);
        }
    }
}

int main() {
    init_random_seed();
    generate_fractal();

    return 0;
}