//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000

typedef struct {
    int x;
    int y;
} Point;

void drawPoint(int x, int y) {
    printf("%c", '.');
}

int isInside(Point p, int x, int y) {
    return (p.x >= x && p.x < x + WIDTH && p.y >= y && p.y < y + HEIGHT);
}

void drawMandelbrot(int x, int y, int maxIterations) {
    int iterations = 0;
    double real = 0, imaginary = 0;
    double tempReal, tempImaginary;
    Point c;

    c.x = x / WIDTH * 3 - 2;
    c.y = y / HEIGHT * 2 - 1;

    while (iterations < maxIterations && abs(real) + abs(imaginary) < 2) {
        tempReal = real * real - imaginary * imaginary + c.x;
        tempImaginary = 2 * real * imaginary + c.y;
        real = tempReal;
        imaginary = tempImaginary;
        iterations++;
    }

    if (iterations == maxIterations) {
        drawPoint(x, y);
    }
}

int main() {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            drawMandelbrot(x, y, MAX_ITERATIONS);
        }
    }

    return 0;
}