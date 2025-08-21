//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000
#define COLOR_MAX 255

typedef struct {
    int x;
    int y;
    int r;
    int g;
    int b;
} Pixel;

void draw_pixel(int x, int y, int r, int g, int b) {
    Pixel pixel = {x, y, r, g, b};
    printf("SetPixel %d,%d,%d,%d,%d\n", x, y, r, g, b);
}

int mandelbrot(double x, double y) {
    double zx = 0, zy = 0;
    int iter = 0;

    while (iter < MAX_ITER && zx * zx + zy * zy < 4) {
        double temp = zx * zx - zy * zy + x;
        zy = 2 * zx * zy + y;
        zx = temp;
        iter++;
    }

    return iter;
}

void generate_fractal() {
    double xmin, xmax, ymin, ymax;
    double x, y;
    int i, j;

    xmin = -2.0;
    xmax = 1.0;
    ymin = -1.5;
    ymax = 1.5;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            x = xmin + (xmax - xmin) * j / (WIDTH - 1);
            y = ymin + (ymax - ymin) * i / (HEIGHT - 1);

            int color = mandelbrot(x, y) % COLOR_MAX;
            draw_pixel(j, i, color, color, color);
        }
    }
}

int main() {
    generate_fractal();
    return 0;
}