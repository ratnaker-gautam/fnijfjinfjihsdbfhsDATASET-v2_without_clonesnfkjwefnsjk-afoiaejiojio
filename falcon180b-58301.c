//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000

typedef struct {
    int x, y;
} Point;

void draw_point(int x, int y, int color) {
    printf("%d,%d:%d\n", x, y, color);
}

int mandelbrot(double x, double y) {
    double real = 0, imaginary = 0;
    int iterations = 0;

    while (iterations < MAX_ITER && pow(real, 2) + pow(imaginary, 2) < 4) {
        double temp_real = pow(real, 2) - pow(imaginary, 2) + x;
        imaginary = 2 * real * imaginary + y;
        real = temp_real;
        iterations++;
    }

    return iterations == MAX_ITER? 0 : iterations;
}

void generate_fractal_async(int start_x, int start_y, int end_x, int end_y) {
    for (int y = start_y; y <= end_y; y++) {
        for (int x = start_x; x <= end_x; x++) {
            int color = mandelbrot((double)x / WIDTH * 3.5 - 2.5, (double)y / HEIGHT * 2 - 1);
            draw_point(x, y, color);
        }
    }
}

int main() {
    pthread_t threads[4];

    for (int i = 0; i < 4; i++) {
        int start_x = i * WIDTH / 4;
        int end_x = (i + 1) * WIDTH / 4;

        int start_y = 0;
        int end_y = HEIGHT;

        pthread_create(&threads[i], NULL, (void *)generate_fractal_async, (void *)&start_x);
        pthread_join(threads[i], NULL);
    }

    return 0;
}