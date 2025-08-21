//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITERATIONS 1000
#define THRESHOLD 4.0

typedef struct {
    int x;
    int y;
} Point;

void draw_pixel(int x, int y, int color) {
    printf("%c%c%c", 0x1b, '2', 'J');
    printf("%d;%d;%d", x, y, color);
}

void fractal_mandelbrot(int x1, int y1, int x2, int y2) {
    int i, j, iterations;
    double real, imag, temp_real, temp_imag;
    Point c, z;

    c.x = x1;
    c.y = y1;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            z.x = 0;
            z.y = 0;
            iterations = 0;

            while (iterations < MAX_ITERATIONS && z.x * z.x + z.y * z.y < THRESHOLD) {
                temp_real = z.x * z.x - z.y * z.y + c.x;
                temp_imag = 2 * z.x * z.y + c.y;
                z.x = temp_real;
                z.y = temp_imag;
                iterations++;
            }

            if (iterations == MAX_ITERATIONS) {
                draw_pixel(j, i, 0);
            } else {
                draw_pixel(j, i, iterations % 8 + 30);
            }
        }
    }
}

int main() {
    int i, j;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fractal_mandelbrot(j, i, j + 1, i + 1);
        }
    }

    return 0;
}