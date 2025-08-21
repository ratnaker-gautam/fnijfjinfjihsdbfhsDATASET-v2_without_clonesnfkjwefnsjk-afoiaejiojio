//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DEPTH 100
#define MAX_COLOR 256
#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

void fractal(int width, int height, int maxDepth, Point center, Point zoom, Color color) {
    int x, y;
    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            Point c = {x, y};
            int iterations = 0;
            while (iterations < maxDepth && mandelbrot(c, center, zoom) < 4.0) {
                c.x = (c.x * c.x) - (c.y * c.y) + center.x;
                c.y = 2 * c.x * c.y + center.y;
                iterations++;
            }
            color_map(iterations, color, &color);
            putpixel(x, y, color);
        }
    }
}

int mandelbrot(Point c, Point center, Point zoom) {
    double real = 0.0, imag = 0.0;
    int iterations = 0;
    while (iterations < MAX_DEPTH && real * real + imag * imag < 4.0) {
        double temp_real = real * real - imag * imag + center.x;
        imag = 2 * real * imag + center.y;
        real = temp_real;
        iterations++;
    }
    return iterations;
}

void color_map(int iterations, Color color, Color *result) {
    int hue = (int) (iterations * (MAX_COLOR / MAX_DEPTH));
    result->r = color.r * hue / 256;
    result->g = color.g * hue / 256;
    result->b = color.b * hue / 256;
}

void putpixel(int x, int y, Color color) {
    printf("#%02X%02X%02X\n", color.r, color.g, color.b);
}

int main() {
    int width = 800, height = 600, maxDepth = 100;
    Point center = {-0.75, 0.0}, zoom = {0.1, 0.0};
    Color color = {255, 0, 0};
    fractal(width, height, maxDepth, center, zoom, color);
    return 0;
}