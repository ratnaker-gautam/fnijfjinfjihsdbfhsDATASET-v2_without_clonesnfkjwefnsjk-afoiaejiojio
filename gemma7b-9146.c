//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

typedef struct Pixel {
    int x, y;
    char color;
} Pixel;

Pixel pixels[MAX_WIDTH * MAX_HEIGHT];

void draw_pixel(int x, int y, char color) {
    pixels[x + MAX_WIDTH * y].x = x;
    pixels[x + MAX_WIDTH * y].y = y;
    pixels[x + MAX_WIDTH * y].color = color;
}

void draw_line(int x1, int y1, int x2, int y2, char color) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx) + abs(dy);

    for (int i = 0; i < steps; i++) {
        int x = x1 + i * dx / steps;
        int y = y1 + i * dy / steps;
        draw_pixel(x, y, color);
    }
}

void draw_circle(int x, int y, int r, char color) {
    for (int i = 0; i < r; i++) {
        int dx = x - i;
        int dy = y - i;
        int distance = dx * dx + dy * dy;
        if (distance < r * r) {
            draw_pixel(dx, dy, color);
        }
    }
}

int main() {
    draw_pixel(10, 10, 'r');
    draw_pixel(10, 11, 'g');
    draw_pixel(10, 12, 'b');
    draw_line(10, 10, 20, 10, 'w');
    draw_circle(10, 10, 5, 'y');

    for (int y = 0; y < MAX_HEIGHT; y++) {
        for (int x = 0; x < MAX_WIDTH; x++) {
            if (pixels[x + MAX_WIDTH * y].color) {
                printf("%c ", pixels[x + MAX_WIDTH * y].color);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}