//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PIXELS (WIDTH * HEIGHT)
#define MAX_ITERATIONS 1000

struct Pixel {
    int x;
    int y;
    int r;
    int g;
    int b;
};

void init_pixels(struct Pixel *pixels) {
    for (int i = 0; i < NUM_PIXELS; i++) {
        pixels[i].x = i % WIDTH;
        pixels[i].y = i / WIDTH;
        pixels[i].r = rand() % 256;
        pixels[i].g = rand() % 256;
        pixels[i].b = rand() % 256;
    }
}

void print_pixels(struct Pixel *pixels) {
    for (int i = 0; i < NUM_PIXELS; i++) {
        printf("%d %d %d\n", pixels[i].r, pixels[i].g, pixels[i].b);
    }
}

void mandelbrot_set(struct Pixel *pixels, int max_iterations, double x_min, double x_max, double y_min, double y_max) {
    double x_scale = (x_max - x_min) / WIDTH;
    double y_scale = (y_max - y_min) / HEIGHT;

    for (int i = 0; i < NUM_PIXELS; i++) {
        double x = x_min + (pixels[i].x * x_scale);
        double y = y_min + (pixels[i].y * y_scale);

        int iterations = 0;
        double x_new = 0;
        double y_new = 0;

        while (iterations < max_iterations && x_new * x_new + y_new * y_new < 4) {
            double x_old = x_new;
            double y_old = y_new;

            x_new = x_old * x_old - y_old * y_old + x;
            y_new = 2 * x_old * y_old + y;

            iterations++;
        }

        pixels[i].r = iterations % 8 * 32;
        pixels[i].g = iterations % 16 * 16;
        pixels[i].b = iterations % 32 * 8;
    }
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    struct Pixel pixels[NUM_PIXELS];
    init_pixels(pixels);

    mandelbrot_set(pixels, MAX_ITERATIONS, -2.0, 1.0, -1.5, 1.5);

    print_pixels(pixels);

    return 0;
}