//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

typedef struct Pixel {
    int r, g, b;
} Pixel;

Pixel pixels[MAX_WIDTH * MAX_HEIGHT];

void draw_pixel(int x, int y, int r, int g, int b) {
    pixels[x + MAX_WIDTH * y].r = r;
    pixels[x + MAX_WIDTH * y].g = g;
    pixels[x + MAX_WIDTH * y].b = b;
}

void draw_line(int x1, int y1, int x2, int y2, int r, int g, int b) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int d = abs(dx) > abs(dy) ? dx : dy;

    for (int i = 0; i <= d; i++) {
        int x = x1 + i * dx / d;
        int y = y1 + i * dy / d;
        draw_pixel(x, y, r, g, b);
    }
}

void draw_circle(int x, int y, int radius, int r, int g, int b) {
    for (int i = 0; i < radius; i++) {
        for (int j = 0; j < radius; j++) {
            int dx = x - i;
            int dy = y - j;
            if (dx * dx + dy * dy <= radius * radius) {
                draw_pixel(x, y, r, g, b);
            }
        }
    }
}

int main() {
    draw_pixel(10, 10, 255, 0, 0);
    draw_line(10, 10, 50, 10, 0, 255, 0);
    draw_circle(20, 20, 5, 0, 255, 0);

    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        printf("%c", pixels[i].r * 2 + pixels[i].g * 2 + pixels[i].b * 2);
    }

    return 0;
}