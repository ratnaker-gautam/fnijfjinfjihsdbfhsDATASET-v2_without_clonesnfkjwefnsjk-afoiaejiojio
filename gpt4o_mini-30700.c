//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 16
#define HEIGHT 8

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    }
}

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

void createPixelArt(char canvas[HEIGHT][WIDTH]) {
    // Draw a simple house
    // Roof
    drawPixel(canvas, 5, 0, '^');
    drawPixel(canvas, 6, 0, '^');
    drawPixel(canvas, 4, 1, '/');
    drawPixel(canvas, 5, 1, '_');
    drawPixel(canvas, 6, 1, '_');
    drawPixel(canvas, 7, 1, '\\');
    
    // House body
    drawPixel(canvas, 4, 2, '|');
    drawPixel(canvas, 7, 2, '|');
    drawPixel(canvas, 4, 3, '|');
    drawPixel(canvas, 7, 3, '|');
    for (int x = 4; x <= 7; x++) {
        drawPixel(canvas, x, 2, '#');
        drawPixel(canvas, x, 3, '#');
    }

    // Door
    drawPixel(canvas, 5, 3, 'D');
    drawPixel(canvas, 6, 3, 'D');
}

int main() {
    char canvas[HEIGHT][WIDTH];

    clearCanvas(canvas);
    createPixelArt(canvas);
    
    printf("Simple Pixel Art:\n");
    printCanvas(canvas);
    
    return 0;
}