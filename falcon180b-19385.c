//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 100
#define ZOOM 1.05
#define COLOR_MAX 255
#define COLOR_MIN 0

typedef struct {
    int x;
    int y;
    int color;
} pixel;

void init_pixels(pixel *pixels) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i].x = 0;
        pixels[i].y = 0;
        pixels[i].color = 0;
    }
}

void draw_pixels(pixel *pixels, int width, int height) {
    for (int i = 0; i < width * height; i++) {
        int x = pixels[i].x * width / 800;
        int y = pixels[i].y * height / 600;
        int color = pixels[i].color;
        printf("\033[48;2;%d;%d;%dm ", color, color, color);
        printf("\033[H");
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < width; k++) {
                if (k == x && j == y) {
                    printf("\033[48;2;%d;%d;%dm ", color, color, color);
                } else {
                    printf("\033[48;2;0;0;0m ");
                }
            }
            printf("\n");
        }
    }
}

int mandelbrot(double x, double y) {
    double real = 0;
    double imag = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && (real * real + imag * imag) < 4) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_fractal(pixel *pixels, int width, int height) {
    double x_min = -2.0;
    double x_max = 1.0;
    double y_min = -1.5;
    double y_max = 1.5;

    for (int i = 0; i < height; i++) {
        double y = y_min + i * (y_max - y_min) / (height - 1);
        for (int j = 0; j < width; j++) {
            double x = x_min + j * (x_max - x_min) / (width - 1);
            int iterations = mandelbrot(x, y);
            double hue = (iterations % 8) * (COLOR_MAX - COLOR_MIN) / 7 + COLOR_MIN;
            pixels[i * width + j].color = hue;
        }
    }
}

int main() {
    pixel pixels[WIDTH * HEIGHT];
    init_pixels(pixels);
    generate_fractal(pixels, WIDTH, HEIGHT);
    draw_pixels(pixels, WIDTH, HEIGHT);
    return 0;
}