//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define WIDTH 800
#define HEIGHT 600
#define ZOOM 0.1

void draw_fractal(int x, int y, int iterations, int color) {
    if (iterations == MAX_ITERATIONS) {
        printf("%d ", color);
    } else if (color == 0) {
        printf(" ");
    } else {
        draw_fractal(x, y, iterations + 1, 0);
        draw_fractal(x + 1, y, iterations + 1, 1);
        draw_fractal(x, y + 1, iterations + 1, 0);
        draw_fractal(x + 1, y + 1, iterations + 1, 1);
    }
}

void generate_fractal(int x, int y, int zoom) {
    double real = -2.0 * zoom * x / WIDTH - 1.0;
    double imag = -2.0 * zoom * y / HEIGHT - 1.0;
    int iterations = 0;

    while (pow(real, 2.0) + pow(imag, 2.0) < 4.0 && iterations < MAX_ITERATIONS) {
        double new_real = pow(real, 2.0) - imag + (-2.0 * zoom * x / WIDTH);
        double new_imag = 2.0 * real * imag + (-2.0 * zoom * y / HEIGHT);
        real = new_real;
        imag = new_imag;
        iterations++;
    }

    draw_fractal(x, y, iterations, 0);
}

int main() {
    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zoom = ZOOM * y / HEIGHT;
            generate_fractal(x, y, zoom);
        }
    }

    return 0;
}