//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLORS 256
#define MAX_ITERATIONS 1000

typedef struct {
    int x, y;
    int color;
} Pixel;

void init_pixels(Pixel pixels[]) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        pixels[i].x = rand() % WIDTH;
        pixels[i].y = rand() % HEIGHT;
        pixels[i].color = rand() % MAX_COLORS;
    }
}

int mandelbrot(double x, double y) {
    int iterations = 0;
    double real = 0, imag = 0;

    for (int i = 0; i < MAX_ITERATIONS; i++) {
        double temp_real = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = temp_real;

        if (real * real + imag * imag > 4) {
            return iterations;
        }

        iterations++;
    }

    return MAX_ITERATIONS;
}

void render_pixels(Pixel pixels[], int width, int height, int max_colors) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int index = y * width + x;
            int color = pixels[index].color % max_colors;

            printf("\033[38;5;%dm ", color);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Pixel pixels[WIDTH * HEIGHT];
    init_pixels(pixels);

    render_pixels(pixels, WIDTH, HEIGHT, MAX_COLORS);

    return 0;
}