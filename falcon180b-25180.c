//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_COLOR 256

// Function to generate a random color
int rand_color() {
    return rand() % MAX_COLOR;
}

// Function to draw a pixel
void draw_pixel(int x, int y, int color) {
    printf("%c%c%c", color >> 16 & 0xFF, color >> 8 & 0xFF, color & 0xFF);
}

// Function to generate a random shape
void rand_shape(int *x, int *y, int *w, int *h) {
    *x = rand() % WIDTH;
    *y = rand() % HEIGHT;
    *w = rand() % (WIDTH / 2) + 1;
    *h = rand() % (HEIGHT / 2) + 1;
}

// Function to generate a random gradient
void rand_gradient(int *color1, int *color2) {
    *color1 = rand_color();
    *color2 = rand_color();
}

// Function to draw a gradient
void draw_gradient(int x, int y, int w, int h, int color1, int color2) {
    int r1, g1, b1, r2, g2, b2;
    int dx, dy, i;

    r1 = (color1 >> 16) & 0xFF;
    g1 = (color1 >> 8) & 0xFF;
    b1 = color1 & 0xFF;

    r2 = (color2 >> 16) & 0xFF;
    g2 = (color2 >> 8) & 0xFF;
    b2 = color2 & 0xFF;

    dx = w / 2;
    dy = h / 2;

    for (i = 0; i < h; i++) {
        int c1 = (r1 * (h - i) + r2 * i) / h;
        int c2 = (g1 * (h - i) + g2 * i) / h;
        int c3 = (b1 * (h - i) + b2 * i) / h;

        draw_pixel(x + i * dx, y + i * dy, (c1 << 16) | (c2 << 8) | c3);
    }
}

int main() {
    srand(time(NULL));

    int x, y, w, h, i;
    int color1, color2;

    printf("P6\n%d %d\n255\n", WIDTH, HEIGHT);

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            rand_shape(&x, &y, &w, &h);

            rand_gradient(&color1, &color2);

            draw_gradient(x, y, w, h, color1, color2);
        }
    }

    return 0;
}