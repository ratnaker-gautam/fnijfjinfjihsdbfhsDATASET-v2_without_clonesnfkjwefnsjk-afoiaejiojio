//Falcon-180B DATASET v1.0 Category: Fractal Generation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    int x, y;
} Point;

void draw_point(int x, int y, int color) {
    printf("%c%c%c", 0x1B, '[', 0x1B);
    printf("0;0H");
    printf("%c%c%c", 0x1B, '%', 0x1B);
    printf("%d;%d m", y, x);
    printf("%c%c%c", 0x1B, '[', 0x1B);
    printf("0;0H");
    printf("%c%c%c", 0x1B, '*', 0x1B);
    printf("%c%c%c", 0x1B, '[', 0x1B);
    printf("0;0H");
}

void draw_pixel(int x, int y, int color) {
    printf("%c%c%c", 0x1B, '[', 0x1B);
    printf("0;0H");
    printf("%c%c%c", 0x1B, '%', 0x1B);
    printf("%d;%d m", y, x);
    printf("%c%c%c", 0x1B, '*', 0x1B);
}

void draw_fractal(int width, int height, int max_iter) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int iter = 0;
            int zx = 0, zy = 0;
            while (iter < max_iter) {
                double real = zx;
                double imag = zy;
                zx = real * real + imag * imag - 1.0;
                zy = 2.0 * real * imag + 1.0;
                iter++;
            }
            int color = iter % 8;
            draw_pixel(x, y, color);
        }
    }
}

int main() {
    system("clear");
    system("tput reset");
    draw_fractal(WIDTH, HEIGHT, MAX_ITER);
    return 0;
}