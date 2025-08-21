//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// function to generate a random color
int randColor() {
    int r = rand() % 256;
    int g = rand() % 256;
    int b = rand() % 256;
    return (r << 16) | (g << 8) | b;
}

// function to print a pixel
void printPixel(int x, int y, int color) {
    printf("%c[%d;%d;%dm ", 27, color >> 16, (color >> 8) & 0xFF, color & 0xFF);
}

// function to generate a line of pixels
void generateLine(int x1, int y1, int x2, int y2, int color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2)? 1 : -1;
    int sy = (y1 < y2)? 1 : -1;
    int err = dx - dy;

    while (1) {
        printPixel(x1, y1, color);
        if (x1 == x2 && y1 == y2) break;
        int e2 = err;
        if (e2 > -dx) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dy) {
            err += dx;
            y1 += sy;
        }
    }
}

// function to generate a fractal pattern
void generateFractal(int x, int y, int size, int color) {
    if (size <= 1) {
        printPixel(x, y, color);
        return;
    }

    int halfSize = size / 2;
    generateFractal(x, y, halfSize, color);
    generateFractal(x + halfSize, y, halfSize, color);
    generateFractal(x, y + halfSize, halfSize, color);
    generateFractal(x + halfSize, y + halfSize, halfSize, color);
}

int main() {
    srand(time(NULL));

    int width = 800;
    int height = 600;
    int fractalSize = 10;
    int fractalCount = 500;

    for (int i = 0; i < fractalCount; i++) {
        int x = rand() % width;
        int y = rand() % height;
        int color = randColor();
        generateFractal(x, y, fractalSize, color);
    }

    return 0;
}