//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 32
#define HEIGHT 32

void drawPixelArt(int x, int y, int size);
void fillSquare(int x, int y, int size);
void printArt();

char canvas[HEIGHT][WIDTH];

int main() {
    // Initialize the canvas with spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }

    // Start drawing the pixel art
    drawPixelArt(0, 0, 8);
    drawPixelArt(16, 0, 8);
    drawPixelArt(0, 16, 8);
    drawPixelArt(16, 16, 8);

    // Print the final canvas
    printArt();

    return 0;
}

void drawPixelArt(int x, int y, int size) {
    if (size < 1) return;

    // Draw a square shape
    fillSquare(x, y, size);

    // Recursively draw smaller squares in the corners
    drawPixelArt(x + size / 4, y + size / 4, size / 2);
    drawPixelArt(x + size / 4, y + 3 * size / 4, size / 2);
    drawPixelArt(x + 3 * size / 4, y + size / 4, size / 2);
    drawPixelArt(x + 3 * size / 4, y + 3 * size / 4, size / 2);
}

void fillSquare(int x, int y, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (x + i < HEIGHT && y + j < WIDTH) {
                canvas[x + i][y + j] = '#'; // Fill the square with '#'
            }
        }
    }
}

void printArt() {
    printf("\nPixel Art Representation:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}