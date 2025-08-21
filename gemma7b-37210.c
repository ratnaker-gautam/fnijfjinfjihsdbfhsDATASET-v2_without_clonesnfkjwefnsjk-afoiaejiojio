//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

typedef struct Pixel {
    int x;
    int y;
    char color;
} Pixel;

Pixel pixels[MAX_WIDTH * MAX_HEIGHT];

void drawPixel(int x, int y, char color) {
    pixels[x + MAX_WIDTH * y].x = x;
    pixels[x + MAX_WIDTH * y].y = y;
    pixels[x + MAX_WIDTH * y].color = color;
}

void drawLine(int x1, int y1, int x2, int y2, char color) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx) + abs(dy);

    for (int i = 0; i < steps; i++) {
        int x = x1 + i * dx / steps;
        int y = y1 + i * dy / steps;
        drawPixel(x, y, color);
    }
}

void drawCircle(int x, int y, int radius, char color) {
    for (int i = 0; i < radius; i++) {
        for (int j = 0; j < radius; j++) {
            int dx = x - i;
            int dy = y - j;
            int distance = dx * dx + dy * dy;

            if (distance < radius * radius && distance > 0) {
                drawPixel(x, y, color);
            }
        }
    }
}

int main() {
    drawPixel(10, 10, 'R');
    drawLine(10, 10, 20, 20, 'G');
    drawCircle(15, 15, 5, 'B');

    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        printf("%c", pixels[i].color);
    }

    printf("\n");

    return 0;
}