//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define MAX_WIDTH 800
#define MAX_HEIGHT 600

typedef struct {
    int x;
    int y;
} Point;

void drawPoint(int x, int y) {
    printf("%d %d\n", x, y);
}

void drawLine(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int step;
    int y;

    if (dy < 0) {
        dy = -dy;
        step = -1;
    } else {
        step = 1;
    }

    for (y = y1; y <= y2; y++) {
        drawPoint(x1, y);
        x1 += dx;
    }
}

int isInMandelbrotSet(double x, double y) {
    int iterations = 0;
    double real = 0;
    double imaginary = 0;

    while (iterations < MAX_ITERATIONS && abs(real) + abs(imaginary) <= 2) {
        double tempReal = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = tempReal;
        iterations++;
    }

    return iterations == MAX_ITERATIONS? true : false;
}

int main() {
    int x, y;
    double xMin = -2.0;
    double xMax = 1.0;
    double yMin = -1.5;
    double yMax = 1.5;
    double dx = (xMax - xMin) / MAX_WIDTH;
    double dy = (yMax - yMin) / MAX_HEIGHT;

    for (y = 0; y < MAX_HEIGHT; y++) {
        for (x = 0; x < MAX_WIDTH; x++) {
            double cReal = xMin + x * dx;
            double cImaginary = yMin + y * dy;

            if (isInMandelbrotSet(cReal, cImaginary)) {
                drawPoint(x, y);
            }
        }
    }

    return 0;
}