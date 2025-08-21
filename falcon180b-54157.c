//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 100

typedef struct {
    double x, y;
} Point;

void draw_point(int x, int y, int color) {
    int offset = y * WIDTH + x;
    printf("#%06X\n", color);
}

int mandelbrot(double x, double y) {
    double real = 0, imag = 0;
    int iter = 0;

    while (iter < MAX_ITER && (real * real + imag * imag) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iter++;
    }

    return iter;
}

void generate_fractal(double xmin, double xmax, double ymin, double ymax) {
    for (int y = 0; y < HEIGHT; y++) {
        double y_scale = (ymax - ymin) / HEIGHT;
        double y_offset = ymin + y * y_scale;

        for (int x = 0; x < WIDTH; x++) {
            double x_scale = (xmax - xmin) / WIDTH;
            double x_offset = xmin + x * x_scale;

            int color = mandelbrot(x_offset, y_offset);
            draw_point(x, y, color);
        }
    }
}

int main() {
    generate_fractal(-2, 1, -1.5, 1.5);

    return 0;
}