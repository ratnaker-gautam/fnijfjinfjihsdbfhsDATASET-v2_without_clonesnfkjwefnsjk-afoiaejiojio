//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WIDTH 80
#define HEIGHT 45

// Function to print a character at a given position
void printChar(int x, int y, char c) {
    printf("%c", c);
}

// Function to draw a circle
void drawCircle(int x, int y, int r) {
    int x1 = x - r, y1 = y - r;
    int x2 = x + r, y2 = y + r;

    for (int i = x1; i <= x2; i++) {
        for (int j = y1; j <= y2; j++) {
            if (i * i + j * j <= r * r) {
                printChar(i, j, '*');
            }
        }
    }
}

// Function to draw a rectangle
void drawRect(int x, int y, int w, int h) {
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            printChar(x + j, y + i, '#');
        }
    }
}

// Function to draw a triangle
void drawTriangle(int x, int y, int w, int h) {
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            if (i == 0 || i == h - 1 || j == 0 || j == w - 1) {
                printChar(x + j, y + i, '*');
            }
        }
    }
}

// Function to draw a heart
void drawHeart(int x, int y, int w, int h) {
    int r = w / 2;
    int x1 = x + r;
    int y1 = y + h / 2 - r;
    int x2 = x + w - r;
    int y2 = y + h / 2 - r;

    drawCircle(x1, y1, r);
    drawCircle(x2, y2, r);
}

// Function to draw a star
void drawStar(int x, int y, int w, int h) {
    int r = w / 2;
    int x1 = x + r;
    int y1 = y + h / 2 - r;
    int x2 = x + w - r;
    int y2 = y + h / 2 - r;

    drawRect(x1, y1, r, r);
    drawRect(x2, y1, r, r);
    drawRect(x1, y2, r, r);
    drawRect(x2, y2, r, r);
}

int main() {
    int x = WIDTH / 2;
    int y = HEIGHT / 2;
    int w = WIDTH / 2;
    int h = HEIGHT / 2;

    drawRect(x - w, y - h, w, h);
    drawCircle(x, y, h);
    drawTriangle(x - w, y - h, w, h);
    drawHeart(x, y, w, h);
    drawStar(x, y, w, h);

    return 0;
}