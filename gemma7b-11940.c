//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 200
#define MAX_COLS 100

typedef struct Pixel {
    int x, y;
    char color;
} Pixel;

Pixel pixels[MAX_LINES][MAX_COLS];

void draw_pixel(int x, int y, char color) {
    pixels[x][y].x = x;
    pixels[x][y].y = y;
    pixels[x][y].color = color;
}

void draw_line(int x1, int y1, int x2, int y2, char color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int steps = dx + dy;

    for (int i = 0; i < steps; i++) {
        int x = x1 + (i * dx) / steps;
        int y = y1 + (i * dy) / steps;
        draw_pixel(x, y, color);
    }
}

void draw_circle(int x, int y, int radius, char color) {
    for (int r = 0; r < radius; r++) {
        for (int theta = 0; theta < 360; theta++) {
            int dx = x + radius * sin(theta) * r;
            int dy = y + radius * cos(theta) * r;
            draw_pixel(dx, dy, color);
        }
    }
}

int main() {
    draw_pixel(50, 50, 'R');
    draw_pixel(50, 51, 'G');
    draw_pixel(50, 52, 'B');
    draw_line(0, 0, 100, 100, 'Y');
    draw_circle(50, 50, 20, 'O');

    for (int l = 0; l < MAX_LINES; l++) {
        for (int c = 0; c < MAX_COLS; c++) {
            if (pixels[l][c].color) {
                printf("%c ", pixels[l][c].color);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}