//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 16
#define HEIGHT 16

// Function to initialize the pixel buffer
void initializeBuffer(char buffer[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            buffer[y][x] = ' '; // Filling buffer with spaces
        }
    }
}

// Function to draw a pixel in the buffer
void drawPixel(char buffer[HEIGHT][WIDTH], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        buffer[y][x] = color; // Set pixel color
    }
}

// Function to display the pixel buffer
void displayBuffer(char buffer[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(buffer[y][x]); // Print each pixel
        }
        putchar('\n');
    }
}

// Function to create a simple pixel art (a smiley face)
void createPixelArt(char buffer[HEIGHT][WIDTH]) {
    // Draw face outline
    for (int x = 3; x < 13; x++) {
        drawPixel(buffer, x, 1, 'O');
        drawPixel(buffer, x, 2, 'O');
        drawPixel(buffer, x, 3, 'O');
        drawPixel(buffer, x, 4, 'O');
    }
    drawPixel(buffer, 3, 5, 'O');
    drawPixel(buffer, 12, 5, 'O');

    // Draw eyes
    drawPixel(buffer, 5, 3, 'X'); // Left eye
    drawPixel(buffer, 10, 3, 'X'); // Right eye

    // Draw smile
    drawPixel(buffer, 7, 8, '_');
    drawPixel(buffer, 8, 9, '_');
    drawPixel(buffer, 6, 9, ' ');
}

// Function to draw a square
void drawSquare(char buffer[HEIGHT][WIDTH], int startX, int startY, int size, char color) {
    for (int y = startY; y < startY + size; y++) {
        for (int x = startX; x < startX + size; x++) {
            drawPixel(buffer, x, y, color);
        }
    }
}

// Function to draw a triangle
void drawTriangle(char buffer[HEIGHT][WIDTH], int baseX, int baseY, int height, char color) {
    for (int i = 0; i < height; i++) {
        for (int j = -i; j <= i; j++) {
            drawPixel(buffer, baseX + j, baseY + i, color);
        }
    }
}

// Function to clear the console for better viewing
void clearConsole() {
    printf("\033[H\033[J"); // ANSI escape code to clear the console
}

int main() {
    char buffer[HEIGHT][WIDTH];

    // Initialize the buffer
    initializeBuffer(buffer);

    // Create the pixel art
    createPixelArt(buffer);
    // Draw a square
    drawSquare(buffer, 0, 7, 5, '#'); // A square in the first row
    // Draw a triangle
    drawTriangle(buffer, 13, 5, 4, '*'); // A triangle on the right

    // Clear console for better appearance
    clearConsole();

    // Display the pixel art
    displayBuffer(buffer);

    return 0;
}