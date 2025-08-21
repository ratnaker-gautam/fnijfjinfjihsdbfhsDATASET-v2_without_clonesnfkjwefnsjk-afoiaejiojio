//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 64
#define HEIGHT 32

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char symbol) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = symbol;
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

void drawRectangle(char canvas[HEIGHT][WIDTH], int x, int y, int width, int height, char symbol) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            drawPixel(canvas, x + j, y + i, symbol);
        }
    }
}

void drawPixelArt(char canvas[HEIGHT][WIDTH]) {
    // Drawing a simple house
    drawRectangle(canvas, 20, 15, 24, 12, '#'); // House body
    drawRectangle(canvas, 24, 11, 8, 4, '^');   // Roof
    drawRectangle(canvas, 25, 16, 6, 6, '*');    // Door
    drawRectangle(canvas, 35, 20, 3, 3, '@');     // Window
    drawRectangle(canvas, 10, 20, 3, 3, '@');      // Window
}

void clearScreen() {
#ifdef UNIX
    system("clear"); // For Unix/Linux systems
#else
    system("cls");   // For Windows systems
#endif
}

int main() {
    char canvas[HEIGHT][WIDTH];

    clearScreen();
    initializeCanvas(canvas);
    
    drawPixelArt(canvas);
    
    printCanvas(canvas);
    
    return 0;
}