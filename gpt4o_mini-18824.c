//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20

void initializeCanvas(char canvas[HEIGHT][WIDTH], char fillChar) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            canvas[i][j] = fillChar;
        }
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

void drawSquare(char canvas[HEIGHT][WIDTH], int startX, int startY, int size, char color) {
    for (int i = startY; i < startY + size; i++) {
        for (int j = startX; j < startX + size; j++) {
            drawPixel(canvas, j, i, color);
        }
    }
}

void drawCircle(char canvas[HEIGHT][WIDTH], int centerX, int centerY, int radius, char color) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int dx = x - centerX;
            int dy = y - centerY;
            if (dx * dx + dy * dy <= radius * radius) {
                drawPixel(canvas, x, y, color);
            }
        }
    }
}

void drawTriangle(char canvas[HEIGHT][WIDTH], int base, int height, char color) {
    int midpoint = base / 2;
    for (int y = 0; y < height; y++) {
        int startX = (base - (y * 2)) / 2; // decreasing base as height increases
        for (int x = startX; x < (startX + (y * 2 + 1)); x++) {
            drawPixel(canvas, x, y, color);
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];

    // Initialize canvas with a space character
    initializeCanvas(canvas, ' ');

    // Use some color codes (though they may display inconsistently in terminal)
    char squareColor = '*';
    char circleColor = 'O';
    char triangleColor = '#';

    // Draw shapes
    drawSquare(canvas, 5, 1, 5, squareColor);
    drawCircle(canvas, 20, 10, 6, circleColor);
    drawTriangle(canvas, 15, 7, triangleColor);

    // Print the pixel art canvas
    printCanvas(canvas);

    return 0;
}