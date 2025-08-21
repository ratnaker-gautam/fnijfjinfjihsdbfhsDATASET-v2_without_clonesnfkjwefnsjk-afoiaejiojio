//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 100
#define THRESHOLD 4.0

int dragon(int x, int y, int iterations) {
    if (iterations == 0) {
        return 0;
    }

    double real = x / (double)WIDTH;
    double imag = y / (double)HEIGHT;

    double zx = 0;
    double zy = 0;

    for (int i = 0; i < iterations; i++) {
        double zx_new = zx*zx - zy*zy + real;
        zy = 2*zx*zy + imag;
        zx = zx_new;
    }

    return iterations % 2 == 0? 0 : 1;
}

void render_fractal(int* buffer, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int iterations = dragon(x, y, MAX_ITERATIONS);
            buffer[y * width + x] = iterations % 8;
        }
    }
}

int main() {
    int* buffer = malloc(WIDTH * HEIGHT * sizeof(int));

    render_fractal(buffer, WIDTH, HEIGHT);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int color = buffer[y * WIDTH + x];

            if (color == 0) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    free(buffer);

    return 0;
}