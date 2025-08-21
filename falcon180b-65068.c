//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_ITER 1000
#define COLOR_MAX 255
#define PI 3.14159265359
#define DEG_TO_RAD 0.0174532925

typedef struct {
    int x, y;
} Point;

void drawPixel(int x, int y, int color) {
    int index = y * WIDTH + x;
    printf("%c%c%c", 0x1b, '[', (color >> 16) & 0xff);
    printf("%c%c%c", (color >> 8) & 0xff, color & 0xff, 0x1b, '[', 0, 'A');
}

int iterate(double x, double y, int iter) {
    if (iter == MAX_ITER) {
        return 0;
    }

    double real = 0, imag = 0;

    for (int i = 0; i < iter; i++) {
        double tempReal = real * real - imag * imag + x;
        imag = 2 * real * imag + y;
        real = tempReal;
    }

    return iter + 1;
}

void fractal(double xMin, double xMax, double yMin, double yMax, int color) {
    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            double x = xMin + (xMax - xMin) * j / (WIDTH - 1);
            double y = yMin + (yMax - yMin) * i / (HEIGHT - 1);

            int iter = iterate(x, y, 0);

            if (iter == MAX_ITER) {
                drawPixel(j, i, 0);
            } else {
                iter = iterate(x, y, iter);
                drawPixel(j, i, iter * COLOR_MAX / MAX_ITER);
            }
        }
    }
}

int main() {
    fractal(-2, 1, -1.5, 1.5, rand() % COLOR_MAX);

    return 0;
}