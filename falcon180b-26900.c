//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define ZOOM_FACTOR 0.8
#define COLOR_MAP_SIZE 256

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

void draw_pixel(int x, int y, Color color) {
    printf("#%02X%02X%02X\n", color.r, color.g, color.b);
}

Color color_map[COLOR_MAP_SIZE];

void generate_color_map() {
    int i;
    for (i = 0; i < COLOR_MAP_SIZE; i++) {
        int r = (int) (255 * i / COLOR_MAP_SIZE);
        int g = (int) (255 * (COLOR_MAP_SIZE - 1 - i) / COLOR_MAP_SIZE);
        int b = 0;
        color_map[i] = (Color) {r, g, b};
    }
}

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imaginary = 0;

    while (iterations < MAX_ITERATIONS && real * real + imaginary * imaginary <= 4) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void fractal(double x_min, double x_max, double y_min, double y_max, double zoom) {
    int i, j;
    double x_offset = (x_min + x_max) / 2 - zoom * (WIDTH / 2);
    double y_offset = (y_min + y_max) / 2 - zoom * (HEIGHT / 2);

    for (i = 0; i < WIDTH; i++) {
        double x = x_min + i * zoom * (x_max - x_min) / WIDTH + x_offset;

        for (j = 0; j < HEIGHT; j++) {
            double y = y_min + j * zoom * (y_max - y_min) / HEIGHT + y_offset;

            int value = mandelbrot(x, y);
            Color color = color_map[value % COLOR_MAP_SIZE];

            draw_pixel(i, j, color);
        }
    }
}

int main() {
    srand(time(NULL));

    generate_color_map();

    fractal(-2, 1, -1.5, 1.5, 1);

    return 0;
}