//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdint.h>

#define MAX_ITERATIONS 1000
#define WIDTH 1024
#define HEIGHT 1024
#define MAX_COLOR 255

typedef struct {
    double x, y;
} Point;

typedef struct {
    double r, g, b;
} Color;

Color get_color(double value, Color min_color, Color max_color) {
    Color color;
    color.r = min_color.r + (max_color.r - min_color.r) * value;
    color.g = min_color.g + (max_color.g - min_color.g) * value;
    color.b = min_color.b + (max_color.b - min_color.b) * value;
    return color;
}

void draw_pixel(int x, int y, Color color) {
    int index = (y * WIDTH) + x;
    if (index >= 0 && index < WIDTH * HEIGHT) {
        uint32_t pixel = (uint32_t) (color.r * MAX_COLOR) << 16 | (uint32_t) (color.g * MAX_COLOR) << 8 | (uint32_t) (color.b * MAX_COLOR);
        printf("%c%c%c", pixel >> 16, (pixel >> 8) & 0xFF, pixel & 0xFF);
    }
}

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imag = 0;

    while (iterations < MAX_ITERATIONS && abs(real) + abs(imag) < 2) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

int main() {
    srand(time(NULL));

    Point center;
    center.x = -0.75;
    center.y = 0;

    Color min_color = {0, 0, 0};
    Color max_color = {255, 255, 255};

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double value = mandelbrot(x / WIDTH * 3 + center.x, y / HEIGHT * 2 + center.y);
            Color color = get_color(value, min_color, max_color);
            draw_pixel(x, y, color);
        }
    }

    return 0;
}