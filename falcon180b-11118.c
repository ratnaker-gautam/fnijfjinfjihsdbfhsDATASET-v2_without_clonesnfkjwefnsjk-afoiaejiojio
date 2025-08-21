//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_ITERATIONS 1000
#define WIDTH 800
#define HEIGHT 800
#define ZOOM 1.05
#define COLOR_MAP_SIZE 256

int color_map[COLOR_MAP_SIZE];

void init_color_map() {
    int i;
    for (i = 0; i < COLOR_MAP_SIZE; i++) {
        color_map[i] = (int) (255 * i / (COLOR_MAP_SIZE - 1));
    }
}

int get_color(double value) {
    int i = (int) (value * (COLOR_MAP_SIZE - 1));
    return color_map[i];
}

void draw_pixel(int x, int y, int color) {
    printf("%c%c%c", 27, 91, color);
    printf("%d,%d", x, y);
    printf("%c%c%c", 27, 91, 0);
}

void draw_fractal(int x, int y, int width, int height, int max_iterations, double zoom, int color) {
    int i, j;
    double c_real, c_imag, z_real, z_imag;
    c_real = -2.0 * zoom * x / width - 1.0;
    c_imag = -2.0 * zoom * y / height - 1.5;
    z_real = 0.0;
    z_imag = 0.0;
    for (i = 0; i < max_iterations; i++) {
        double temp_real, temp_imag;
        temp_real = z_real * z_real - z_imag * z_imag + c_real;
        temp_imag = 2.0 * z_real * z_imag + c_imag;
        z_real = temp_real;
        z_imag = temp_imag;
        if (z_real * z_real + z_imag * z_imag > 4.0) {
            draw_pixel(x, y, color);
            break;
        }
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    init_color_map();
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            int color = rand() % COLOR_MAP_SIZE;
            draw_fractal(j, i, WIDTH, HEIGHT, MAX_ITERATIONS, ZOOM, color);
        }
    }
    return 0;
}