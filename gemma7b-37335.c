//Gemma-7B DATASET v1.0 Category: Image Editor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct Pixel {
    int r, g, b, a;
} Pixel;

Pixel pixels[MAX_WIDTH][MAX_HEIGHT];

void draw_pixel(int x, int y, Pixel pixel) {
    pixels[x][y] = pixel;
}

void draw_line(int x1, int y1, int x2, int y2, Pixel color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int d = dx + dy;
    int steps = 0;

    Pixel current_pixel = pixels[x1][y1];

    for (int i = 0; i < d; i++) {
        int x = x1 + steps * dx / d;
        int y = y1 + steps * dy / d;

        draw_pixel(x, y, color);

        steps++;
    }
}

void morph_image(Pixel source, Pixel target) {
    int w = source.r - target.r;
    int h = source.g - target.g;
    int b = source.b - target.b;

    draw_line(source.r, source.g, source.r + w, source.g, target);
    draw_line(source.r, source.g, source.r, source.g + h, target);
    draw_line(source.r, source.g, source.r + w, source.g + h, target);
}

int main() {
    Pixel pixel1 = {100, 100, 100, 255};
    Pixel pixel2 = {255, 255, 255, 255};

    draw_pixel(100, 100, pixel1);
    draw_pixel(200, 200, pixel2);

    morph_image(pixel1, pixel2);

    for (int x = 0; x < MAX_WIDTH; x++) {
        for (int y = 0; y < MAX_HEIGHT; y++) {
            Pixel pixel = pixels[x][y];

            printf("(%d, %d, %d, %d)\n", pixel.r, pixel.g, pixel.b, pixel.a);
        }
    }

    return 0;
}