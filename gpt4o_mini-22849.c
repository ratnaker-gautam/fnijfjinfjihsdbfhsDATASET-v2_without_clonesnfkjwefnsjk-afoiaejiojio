//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 32
#define HEIGHT 32

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' '; // Initialize the canvas with spaces
        }
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color; // Set the pixel at (x, y) to the specified color
    }
}

void renderCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]); // Print each pixel on the screen
        }
        putchar('\n'); // Newline after each row
    }
}

void drawRectangle(char canvas[HEIGHT][WIDTH], int x, int y, int width, int height, char color) {
    for (int j = 0; j < height; j++) {
        for (int i = 0; i < width; i++) {
            drawPixel(canvas, x + i, y + j, color); // Draw the rectangle using pixels
        }
    }
}

void drawCircle(char canvas[HEIGHT][WIDTH], int centerX, int centerY, int radius, char color) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                drawPixel(canvas, centerX + x, centerY + y, color); // Use the equation of a circle
            }
        }
    }
}

void drawTriangle(char canvas[HEIGHT][WIDTH], int x1, int y1, int x2, int y2, int x3, int y3, char color) {
    // Draw edges of the triangle
    // Using a simple line drawing algorithm
    for (int i = 0; i < 256; i++) {
        int x = x1 + (x2 - x1) * i / 255;
        int y = y1 + (y2 - y1) * i / 255;
        drawPixel(canvas, x, y, color);
    }
    for (int i = 0; i < 256; i++) {
        int x = x2 + (x3 - x2) * i / 255;
        int y = y2 + (y3 - y2) * i / 255;
        drawPixel(canvas, x, y, color);
    }
    for (int i = 0; i < 256; i++) {
        int x = x3 + (x1 - x3) * i / 255;
        int y = y3 + (y1 - y3) * i / 255;
        drawPixel(canvas, x, y, color);
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    initializeCanvas(canvas);

    printf("Welcome to the Pixel Art Generator!\n");

    // Let's create some interesting shapes
    drawRectangle(canvas, 5, 5, 10, 4, '#'); // A rectangle
    drawCircle(canvas, 20, 15, 5, '*'); // A circle
    drawTriangle(canvas, 1, 28, 5, 20, 10, 28, '+'); // A triangle

    // Render the canvas
    printf("\nHere's your pixel art:\n");
    renderCanvas(canvas);

    // Adding a title below the art
    printf("\nPixel Art Complete! What will you create next?\n");
    
    return 0;
}