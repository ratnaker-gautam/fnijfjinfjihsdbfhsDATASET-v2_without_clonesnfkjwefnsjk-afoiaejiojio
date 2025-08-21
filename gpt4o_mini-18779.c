//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

void initializeCanvas(char canvas[HEIGHT][WIDTH]);
void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char glyph);
void printCanvas(char canvas[HEIGHT][WIDTH]);
void generateArt(char canvas[HEIGHT][WIDTH]);

int main() {
    char canvas[HEIGHT][WIDTH];

    // Seed random number generator
    srand(time(0));

    // Initialize the canvas
    initializeCanvas(canvas);

    // Generate pixel art
    generateArt(canvas);

    // Print the pixel art canvas
    printCanvas(canvas);

    return 0;
}

// Function to initialize the canvas with spaces
void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

// Function to draw a pixel on the canvas
void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char glyph) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = glyph;
    }
}

// Function to print the pixel art canvas to the console
void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

// Function to generate random pixel art
void generateArt(char canvas[HEIGHT][WIDTH]) {
    int numPixels = (WIDTH * HEIGHT) / 10; // Number of pixels to draw

    for (int i = 0; i < numPixels; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        char glyph = (rand() % 2) ? '#' : '*'; // Two different pixel glyphs
        drawPixel(canvas, x, y, glyph);
    }

    // Adding a simple rectangle
    int rectX = 10, rectY = 5, rectWidth = 20, rectHeight = 10;
    for (int y = rectY; y < rectY + rectHeight; y++) {
        for (int x = rectX; x < rectX + rectWidth; x++) {
            drawPixel(canvas, x, y, '@');
        }
    }
}