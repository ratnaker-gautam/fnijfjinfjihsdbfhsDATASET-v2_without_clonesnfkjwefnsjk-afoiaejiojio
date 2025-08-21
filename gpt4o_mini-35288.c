//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 10

// Define the pixel colors
#define WHITE 'W'
#define BLACK 'B'
#define RED 'R'
#define GREEN 'G'
#define BLUE 'B'
#define YELLOW 'Y'

// Function to initialize the canvas
void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = WHITE; // Fill the canvas with white pixels
        }
    }
}

// Function to print the canvas
void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", canvas[i][j]);
        }
        printf("\n");
    }
}

// Function to draw a pixel on the canvas
void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    } else {
        printf("Coordinates (%d,%d) are out of bounds.\n", x, y);
    }
}

// Function to draw a rectangle
void drawRectangle(char canvas[HEIGHT][WIDTH], int x, int y, int width, int height, char color) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            drawPixel(canvas, x + j, y + i, color);
        }
    }
}

// Function to draw a filled circle using midpoint algorithm
void drawCircle(char canvas[HEIGHT][WIDTH], int centerX, int centerY, int radius, char color) {
    int x = radius;
    int y = 0;
    int decision = 1 - radius; // Decision parameter

    while (x >= y) {
        drawPixel(canvas, centerX + x, centerY + y, color);
        drawPixel(canvas, centerX - x, centerY + y, color);
        drawPixel(canvas, centerX + x, centerY - y, color);
        drawPixel(canvas, centerX - x, centerY - y, color);
        drawPixel(canvas, centerX + y, centerY + x, color);
        drawPixel(canvas, centerX - y, centerY + x, color);
        drawPixel(canvas, centerX + y, centerY - x, color);
        drawPixel(canvas, centerX - y, centerY - x, color);
        y++;

        if (decision <= 0) {
            decision += (2 * y) + 1; // Move down vertically
        } else {
            x--;
            decision += (2 * y) - (2 * x) + 1; // Move down diagonally
        }
    }
}

// Function for a simple pixel art creation
void createPixelArt(char canvas[HEIGHT][WIDTH]) {
    // Draw a rectangle as a background
    drawRectangle(canvas, 0, 0, WIDTH, HEIGHT, BLUE);

    // Draw a yellow sun
    drawCircle(canvas, 15, 2, 3, YELLOW);
    
    // Draw a green tree trunk
    drawRectangle(canvas, 6, 5, 2, 4, GREEN);

    // Draw the tree foliage
    drawCircle(canvas, 7, 4, 3, GREEN);
    drawCircle(canvas, 7, 3, 3, GREEN);
    
    // Draw a red house
    drawRectangle(canvas, 10, 6, 5, 4, RED);
    
    // Draw a white door
    drawRectangle(canvas, 12, 8, 2, 2, WHITE);
    
    // Draw a roof
    for (int i = 0; i < 5; i++) {
        drawPixel(canvas, 10 + i, 6, BLACK); // Roof line
        drawPixel(canvas, 14 - i, 6, BLACK);
    }
}

// The main function to generate pixel art
int main() {
    char canvas[HEIGHT][WIDTH];
    initializeCanvas(canvas);
    createPixelArt(canvas);
    printCanvas(canvas);
    
    return 0;
}