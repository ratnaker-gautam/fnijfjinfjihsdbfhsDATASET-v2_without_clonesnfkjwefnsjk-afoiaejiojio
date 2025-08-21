//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CANVAS_WIDTH 40
#define CANVAS_HEIGHT 20

// Function prototypes
void initializeCanvas(char canvas[CANVAS_HEIGHT][CANVAS_WIDTH]);
void drawRectangle(char canvas[CANVAS_HEIGHT][CANVAS_WIDTH], int startX, int startY, int width, int height, char symbol);
void drawCircle(char canvas[CANVAS_HEIGHT][CANVAS_WIDTH], int centerX, int centerY, int radius, char symbol);
void printCanvas(char canvas[CANVAS_HEIGHT][CANVAS_WIDTH]);

int main() {
    char canvas[CANVAS_HEIGHT][CANVAS_WIDTH];
    
    // Initialize canvas
    initializeCanvas(canvas);
    
    // Draw various shapes
    drawRectangle(canvas, 1, 1, 10, 5, '#');    // Draw a rectangle
    drawCircle(canvas, 20, 10, 8, 'o');          // Draw a circle
    
    // Print the canvas
    printCanvas(canvas);
    
    return 0;
}

// Function to initialize the canvas with spaces
void initializeCanvas(char canvas[CANVAS_HEIGHT][CANVAS_WIDTH]) {
    for(int i = 0; i < CANVAS_HEIGHT; i++) {
        for(int j = 0; j < CANVAS_WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

// Function to draw a rectangle on the canvas
void drawRectangle(char canvas[CANVAS_HEIGHT][CANVAS_WIDTH], int startX, int startY, int width, int height, char symbol) {
    for(int i = startY; i < startY + height && i < CANVAS_HEIGHT; i++) {
        for(int j = startX; j < startX + width && j < CANVAS_WIDTH; j++) {
            canvas[i][j] = symbol;
        }
    }
}

// Function to draw a circle on the canvas using midpoint circle algorithm
void drawCircle(char canvas[CANVAS_HEIGHT][CANVAS_WIDTH], int centerX, int centerY, int radius, char symbol) {
    int x = radius, y = 0;
    int radiusError = 1 - x;

    while (x >= y) {
        // Drawing pixels in all 8 octants
        if (centerX + x < CANVAS_WIDTH && centerY + y < CANVAS_HEIGHT) canvas[centerY + y][centerX + x] = symbol;
        if (centerX - x >= 0 && centerY + y < CANVAS_HEIGHT) canvas[centerY + y][centerX - x] = symbol;
        if (centerX + x < CANVAS_WIDTH && centerY - y >= 0) canvas[centerY - y][centerX + x] = symbol;
        if (centerX - x >= 0 && centerY - y >= 0) canvas[centerY - y][centerX - x] = symbol;
        if (centerX + y < CANVAS_WIDTH && centerY + x < CANVAS_HEIGHT) canvas[centerY + x][centerX + y] = symbol;
        if (centerX - y >= 0 && centerY + x < CANVAS_HEIGHT) canvas[centerY + x][centerX - y] = symbol;
        if (centerX + y < CANVAS_WIDTH && centerY - x >= 0) canvas[centerY - x][centerX + y] = symbol;
        if (centerX - y >= 0 && centerY - x >= 0) canvas[centerY - x][centerX - y] = symbol;

        y++;

        if (radiusError < 0) {
            radiusError += 2 * y + 1;
        } else {
            x--;
            radiusError += 2 * (y - x + 1);
        }
    }
}

// Function to print the canvas to the console
void printCanvas(char canvas[CANVAS_HEIGHT][CANVAS_WIDTH]) {
    for(int i = 0; i < CANVAS_HEIGHT; i++) {
        for(int j = 0; j < CANVAS_WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}