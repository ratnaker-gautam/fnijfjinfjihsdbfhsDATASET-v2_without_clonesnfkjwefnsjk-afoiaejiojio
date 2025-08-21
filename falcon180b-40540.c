//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PIXELS (WIDTH * HEIGHT)
#define MAX_ITERATIONS 1000

typedef struct {
    int x;
    int y;
    int color;
} Pixel;

void init_pixels(Pixel* pixels) {
    for (int i = 0; i < NUM_PIXELS; i++) {
        pixels[i].x = rand() % WIDTH;
        pixels[i].y = rand() % HEIGHT;
        pixels[i].color = rand() % 256;
    }
}

void draw_pixel(int x, int y, int color) {
    printf("\033[38;2;%d;%d;%dm ", color, color, color);
    printf("\033[48;2;%d;%d;%dm ", color, color, color);
    printf("\033[2K");
}

void draw_pixels(Pixel* pixels) {
    for (int i = 0; i < NUM_PIXELS; i++) {
        draw_pixel(pixels[i].x, pixels[i].y, pixels[i].color);
    }
}

int mandelbrot(double x, double y) {
    double real = 0;
    double imaginary = 0;
    int iterations = 0;

    while (iterations < MAX_ITERATIONS && real * real + imaginary * imaginary <= 4) {
        double temp_real = real * real - imaginary * imaginary + x;
        imaginary = 2 * real * imaginary + y;
        real = temp_real;
        iterations++;
    }

    return iterations;
}

void generate_mandelbrot(Pixel* pixels) {
    srand(time(NULL));
    init_pixels(pixels);

    for (int i = 0; i < NUM_PIXELS; i++) {
        double x = (double)pixels[i].x / WIDTH * 3 - 2;
        double y = (double)pixels[i].y / HEIGHT * 2 - 1;
        int iterations = mandelbrot(x, y);
        int color = (iterations % 8) * 32 + 16;
        pixels[i].color = color;
    }
}

int main() {
    Pixel pixels[NUM_PIXELS];
    generate_mandelbrot(pixels);
    draw_pixels(pixels);
    return 0;
}