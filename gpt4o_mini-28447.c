//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 64
#define HEIGHT 32

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = '#';
    }
}

void drawSquare(char canvas[HEIGHT][WIDTH], int x, int y, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            drawPixel(canvas, x + j, y + i);
        }
    }
}

void drawCircle(char canvas[HEIGHT][WIDTH], int centerX, int centerY, int radius) {
    for (int i = 0; i <= 2 * radius; i++) {
        for (int j = 0; j <= 2 * radius; j++) {
            int dx = radius - j; 
            int dy = radius - i; 
            if ((dx * dx + dy * dy) <= (radius * radius)) {
                drawPixel(canvas, centerX - radius + j, centerY - radius + i);
            }
        }
    }
}

void drawLine(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    float xIncrement = dx / (float)steps;
    float yIncrement = dy / (float)steps;
    float x = x1;
    float y = y1;
    for (int i = 0; i <= steps; i++) {
        drawPixel(canvas, (int)x, (int)y);
        x += xIncrement;
        y += yIncrement;
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

void createArt(char canvas[HEIGHT][WIDTH]) {
    // Draw a rectangle
    drawSquare(canvas, 5, 5, 10);
    
    // Draw a circle
    drawCircle(canvas, 40, 12, 8);
    
    // Draw diagonal lines
    drawLine(canvas, 0, 0, WIDTH - 1, HEIGHT - 1);
    drawLine(canvas, 0, HEIGHT - 1, WIDTH - 1, 0);
    
    // Draw another square
    drawSquare(canvas, 25, 20, 4);
}

int main(void) {
    char canvas[HEIGHT][WIDTH];
    
    initializeCanvas(canvas);
    createArt(canvas);
    
    printCanvas(canvas);
    
    return 0;
}