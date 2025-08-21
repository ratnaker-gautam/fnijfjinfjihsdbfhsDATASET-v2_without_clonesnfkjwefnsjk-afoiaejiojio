//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define PIXEL_CHAR '█'
#define EMPTY_CHAR ' '

void drawPixelArt(char canvas[HEIGHT][WIDTH], int x, int y, char pixelChar) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = pixelChar;
    }
}

void renderCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = EMPTY_CHAR;
        }
    }
}

void generateRainbow(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT / 2) {
                drawPixelArt(canvas, x, y, PIXEL_CHAR);
            }
        }
    }
}

void createHeart(char canvas[HEIGHT][WIDTH]) {
    int heart[][2] = {
        { 10, 5 }, { 11, 5 }, { 7, 6 }, { 8, 6 }, { 9, 6 }, { 6, 7 },
        { 10, 7 }, { 8, 7 }, { 9, 7 }, { 5, 8 }, { 10, 8 }, { 6, 9 },
        { 7, 9 }, { 8, 9 }, { 9, 9 }, { 10, 9 }, { 6, 10 }, { 7, 10 },
        { 8, 10 }, { 9, 10 }, { 10, 10 }
    };
    int heart_size = sizeof(heart) / sizeof(heart[0]);

    for (int i = 0; i < heart_size; i++) {
        drawPixelArt(canvas, heart[i][0], heart[i][1], PIXEL_CHAR);
    }
}

void drawRectangle(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2) {
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            drawPixelArt(canvas, x, y, PIXEL_CHAR);
        }
    }
}

void generateArt(char canvas[HEIGHT][WIDTH]) {
    clearCanvas(canvas);
    generateRainbow(canvas);
    createHeart(canvas);
    drawRectangle(canvas, 15, 0, 24, 3);
}

int main() {
    char canvas[HEIGHT][WIDTH];
    generateArt(canvas);
    renderCanvas(canvas);
    
    return 0;
}