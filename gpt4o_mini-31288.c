//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 16
#define PIXEL '#'
#define BACKGROUND ' '

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = BACKGROUND;
        }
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

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = PIXEL;
    }
}

void drawSquare(char canvas[HEIGHT][WIDTH], int startX, int startY, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            drawPixel(canvas, startX + j, startY + i);
        }
    }
}

void drawCircle(char canvas[HEIGHT][WIDTH], int centerX, int centerY, int radius) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                drawPixel(canvas, centerX + x, centerY + y);
            }
        }
    }
}

void drawPattern(char canvas[HEIGHT][WIDTH]) {
    int squareSize = 3;
    drawSquare(canvas, 5, 5, squareSize);
    drawSquare(canvas, 15, 5, squareSize);
    drawSquare(canvas, 25, 5, squareSize);
    drawCircle(canvas, 10, 10, 4);
    drawCircle(canvas, 22, 10, 4);
}

void clearScreen() {
    printf("\033[H\033[J");
}

int main() {
    char canvas[HEIGHT][WIDTH];
    clearCanvas(canvas);
    drawPattern(canvas);

    clearScreen();
    printCanvas(canvas);

    return 0;
}