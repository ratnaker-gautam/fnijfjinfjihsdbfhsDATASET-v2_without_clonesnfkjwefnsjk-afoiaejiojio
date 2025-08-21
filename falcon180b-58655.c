//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

typedef struct {
    double x, y;
} Point;

void drawPixel(int x, int y, int color) {
    printf("\033[48;2;%d;%d;%dm ", color, color, color);
    printf("\033[H");
    for (int i = 0; i < y; i++) {
        printf("\n");
    }
    for (int i = 0; i < x; i++) {
        printf(" ");
    }
}

int main() {
    srand(time(NULL));
    int seed = rand() % 1000000;
    printf("Seed: %d\n", seed);

    Point c = { -0.70176, 0.3842 };
    double dx = 2.0 / WIDTH;
    double dy = 2.0 / HEIGHT;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Point z = { x * dx - 1.5, y * dy - 1.0 };
            int iterations = mandelbrotIterations(z, c, MAX_ITERATIONS);

            if (iterations == MAX_ITERATIONS) {
                drawPixel(x, y, 0);
            } else {
                int color = (iterations * 32) % 256;
                drawPixel(x, y, color);
            }
        }
    }

    return 0;
}

int mandelbrotIterations(Point z, Point c, int maxIterations) {
    double real = 0.0;
    double imag = 0.0;
    for (int i = 0; i < maxIterations; i++) {
        double newReal = real * real - imag * imag + c.x;
        double newImag = 2.0 * real * imag + c.y;
        if (newReal * newReal + newImag * newImag > 4.0) {
            return i;
        }
        real = newReal;
        imag = newImag;
    }
    return maxIterations;
}