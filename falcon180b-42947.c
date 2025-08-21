//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 100

typedef struct {
    int x;
    int y;
} Point;

void draw_point(int x, int y, int color) {
    printf("*%d*", color);
}

int is_inside(Point point, int xmin, int xmax, int ymin, int ymax) {
    if (point.x >= xmin && point.x <= xmax && point.y >= ymin && point.y <= ymax) {
        return 1;
    }
    return 0;
}

int iterate(double x, double y, int iterations) {
    double real = 0;
    double imag = 0;
    for (int i = 0; i < iterations; i++) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
    }
    return iterations;
}

void generate_fractal(int xmin, int xmax, int ymin, int ymax, int max_iterations) {
    for (int y = ymin; y <= ymax; y++) {
        for (int x = xmin; x <= xmax; x++) {
            double real = (double)x / WIDTH * 4 - 2;
            double imag = (double)y / HEIGHT * 3 - 1.5;
            int iterations = iterate(real, imag, max_iterations);
            if (iterations == max_iterations) {
                draw_point(x, y, 0);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int xmin = rand() % WIDTH;
    int ymin = rand() % HEIGHT;
    int xmax = xmin + WIDTH / 2;
    int ymax = ymin + HEIGHT / 2;
    generate_fractal(xmin, xmax, ymin, ymax, MAX_ITERATIONS);
    return 0;
}