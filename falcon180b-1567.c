//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512

typedef struct {
    int x, y;
} Point;

typedef struct {
    int r, g, b;
} Color;

Color get_pixel(int x, int y) {
    Color pixel;
    pixel.r = rand() % 256;
    pixel.g = rand() % 256;
    pixel.b = rand() % 256;
    return pixel;
}

void set_pixel(int x, int y, Color color) {
    printf("Setting pixel at (%d, %d) to (%d, %d, %d)\n", x, y, color.r, color.g, color.b);
}

void draw_circle(int x, int y, int radius) {
    int i, j;
    int dx = 0 - x;
    int dy = 0 - y;
    int err = dx;
    int e2 = 0;

    while (dx >= 0) {
        set_pixel(x, y, get_pixel(x, y));
        set_pixel(x + 1, y, get_pixel(x + 1, y));
        set_pixel(x, y + 1, get_pixel(x, y + 1));
        set_pixel(x + 1, y + 1, get_pixel(x + 1, y + 1));

        e2 = err;
        if (e2 - dy <= 0) {
            dy -= 1;
            err += 1;
        }

        if (e2 + dy >= 0) {
            dx += 1;
            err += 1;
        }

        x += 1;
        y += 1;
    }
}

void main() {
    srand(time(NULL));
    int x, y;

    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            set_pixel(x, y, get_pixel(x, y));
        }
    }

    draw_circle(WIDTH / 2, HEIGHT / 2, 100);

    printf("Drawing complete!\n");
}