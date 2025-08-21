//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define COLOR_MAP_SIZE 256

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

Color color_map[COLOR_MAP_SIZE];

void init_color_map() {
    int i;
    for (i = 0; i < COLOR_MAP_SIZE; i++) {
        color_map[i].r = (int) (255 * i / COLOR_MAP_SIZE);
        color_map[i].g = (int) (255 * i / COLOR_MAP_SIZE);
        color_map[i].b = (int) (255 * i / COLOR_MAP_SIZE);
    }
}

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imag = 0;

    while (iterations < MAX_ITERATIONS && (real * real + imag * imag) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void draw_fractal(int width, int height, Point center, double zoom) {
    int x, y;
    double x_min = center.x - zoom;
    double x_max = center.x + zoom;
    double y_min = center.y - zoom;
    double y_max = center.y + zoom;

    for (y = 0; y < height; y++) {
        double y_value = y_min + (y * (y_max - y_min) / (height - 1));

        for (x = 0; x < width; x++) {
            double x_value = x_min + (x * (x_max - x_min) / (width - 1));
            int iterations = mandelbrot(x_value, y_value);
            Color color = color_map[iterations % COLOR_MAP_SIZE];

            printf("%c%c%c", color.r, color.g, color.b);
        }
    }
}

int main() {
    srand(time(NULL));
    init_color_map();

    int width = WIDTH;
    int height = HEIGHT;
    Point center = { -0.75, 0 };
    double zoom = 1;

    draw_fractal(width, height, center, zoom);

    return 0;
}