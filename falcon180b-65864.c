//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITERATIONS 1000
#define COLOR_RED 0xFF0000
#define COLOR_GREEN 0x00FF00
#define COLOR_BLUE 0x0000FF

void fractal(int x, int y, int iterations) {
    if (iterations == 0) {
        return;
    }
    double real = x / (double)WIDTH * 3.0 - 2.0;
    double imaginary = y / (double)HEIGHT * 2.0 - 1.0;
    double zx = 0.0, zy = 0.0;
    int i;
    for (i = 0; i < iterations; i++) {
        double temp = zx * zx - zy * zy + real;
        zy = 2.0 * zx * zy + imaginary;
        zx = temp;
    }
    int color = 0;
    if (zx * zx + zy * zy < 4.0) {
        color = COLOR_RED;
    } else if (zx * zx + zy * zy < 16.0) {
        color = COLOR_GREEN;
    } else {
        color = COLOR_BLUE;
    }
    putpixel(x, y, color);
}

void putpixel(int x, int y, int color) {
    int index = y * WIDTH + x;
    printf("%c", (color >> 16) & 0xFF);
    printf("%c", (color >> 8) & 0xFF);
    printf("%c", color & 0xFF);
}

int main() {
    int x, y;
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            fractal(x, y, MAX_ITERATIONS);
        }
    }
    return 0;
}