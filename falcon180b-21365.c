//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_COUNT 256

// Function prototypes
void fractal_generation(int x, int y, int max_iterations);
void set_pixel(int x, int y, int color);
int get_color(double value);

int main() {
    srand(time(NULL));

    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            fractal_generation(x, y, MAX_ITERATIONS);
        }
    }

    return 0;
}

void fractal_generation(int x, int y, int max_iterations) {
    double real = (double)x / WIDTH;
    double imag = (double)y / HEIGHT;

    int iterations = 0;
    double zx = 0, zy = 0;
    while (iterations < max_iterations && zx * zx + zy * zy < 4) {
        double temp = zx * zx - zy * zy + real;
        zy = 2 * zx * zy + imag;
        zx = temp;
        iterations++;
    }

    set_pixel(x, y, get_color(iterations));
}

void set_pixel(int x, int y, int color) {
    int index = y * WIDTH + x;
    printf("%d ", color);
}

int get_color(double value) {
    int color = (int)((value / MAX_ITERATIONS) * COLOR_COUNT);
    return color;
}