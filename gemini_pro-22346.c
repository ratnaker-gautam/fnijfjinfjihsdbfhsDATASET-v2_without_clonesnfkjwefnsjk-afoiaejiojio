//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];

void clearGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
}

void plot(int x, int y, char c) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        grid[y][x] = c;
    }
}

void line(int x0, int y0, int x1, int y1, char c) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = (dx > dy ? dx : -dy) / 2;

    while (x0 != x1 || y0 != y1) {
        plot(x0, y0, c);
        int e2 = err;
        if (e2 > -dx) { err -= dy; x0 += sx; }
        if (e2 < dy) { err += dx; y0 += sy; }
    }
}

void circle(int x0, int y0, int radius, char c) {
    int x = 0, y = radius;
    int dp = 1 - radius;

    while (y >= x) {
        plot(x0 + x, y0 + y, c);
        plot(x0 + y, y0 + x, c);
        plot(x0 - x, y0 + y, c);
        plot(x0 - y, y0 + x, c);
        plot(x0 + x, y0 - y, c);
        plot(x0 + y, y0 - x, c);
        plot(x0 - x, y0 - y, c);
        plot(x0 - y, y0 - x, c);

        if (dp < 0) dp += 2 * x + 3;
        else {
            dp += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    clearGrid();
    line(0, 0, WIDTH - 1, HEIGHT - 1, '*');
    line(0, HEIGHT - 1, WIDTH - 1, 0, '*');
    circle(WIDTH / 2, HEIGHT / 2, 10, '*');
    printGrid();
    return 0;
}