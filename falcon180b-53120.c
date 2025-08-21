//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PIXELS (WIDTH * HEIGHT)
#define MAX_ITERATIONS 1000

typedef struct {
    int x;
    int y;
} Point;

void init_pixels(int pixels[]) {
    for (int i = 0; i < NUM_PIXELS; i++) {
        pixels[i] = 0;
    }
}

void generate_mandelbrot(int pixels[], Point viewport, int max_iterations) {
    double x_min = viewport.x;
    double x_max = viewport.x + WIDTH;
    double y_min = viewport.y;
    double y_max = viewport.y + HEIGHT;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double c_real = x_min + (x * (x_max - x_min)) / WIDTH;
            double c_imag = y_min + (y * (y_max - y_min)) / HEIGHT;

            int iterations = 0;
            double z_real = 0;
            double z_imag = 0;

            while (iterations < max_iterations && z_real * z_real + z_imag * z_imag < 4) {
                double z_real_new = z_real * z_real - z_imag * z_imag + c_real;
                double z_imag_new = 2 * z_real * z_imag + c_imag;

                z_real = z_real_new;
                z_imag = z_imag_new;

                iterations++;
            }

            pixels[(y * WIDTH) + x] = iterations % 8;
        }
    }
}

void print_pixels(int pixels[]) {
    for (int i = 0; i < NUM_PIXELS; i++) {
        printf("%c", "0123456789abcdef"[pixels[i]]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    int pixels[NUM_PIXELS];
    init_pixels(pixels);

    Point viewport = {0, 0};
    viewport.x = rand() % (WIDTH - 100) + 50;
    viewport.y = rand() % (HEIGHT - 100) + 50;

    generate_mandelbrot(pixels, viewport, MAX_ITERATIONS);

    print_pixels(pixels);

    return 0;
}