//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants for the pixel art dimensions
#define WIDTH 16
#define HEIGHT 16
#define PIXEL '#'

// Function to initialize the canvas
void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' '; // Fill with spaces
        }
    }
}

// Function to print the canvas
void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

// Function to draw a rectangle on the canvas
void drawRectangle(char canvas[HEIGHT][WIDTH], int x, int y, int width, int height) {
    for (int i = y; i < y + height && i < HEIGHT; i++) {
        for (int j = x; j < x + width && j < WIDTH; j++) {
            canvas[i][j] = PIXEL; // Set pixel to drawing character
        }
    }
}

// Function to draw a triangle on the canvas
void drawTriangle(char canvas[HEIGHT][WIDTH], int x, int y, int size) {
    for (int i = 0; i < size && (y + i) < HEIGHT; i++) {
        for (int j = 0; j <= i && (x + j) < WIDTH; j++) {
            canvas[y + i][x + j] = PIXEL; // Set pixels for triangle
        }
    }
}

// Function to draw a circle using midpoint circle algorithm
void drawCircle(char canvas[HEIGHT][WIDTH], int centerX, int centerY, int radius) {
    int x = radius, y = 0;
    int decisionOver2 = 1 - x; // Decision criterion

    while (y <= x) {
        // Draw the circle in all octants
        if (centerX + x < WIDTH && centerY + y < HEIGHT) canvas[centerY + y][centerX + x] = PIXEL;
        if (centerX + y < WIDTH && centerY + x < HEIGHT) canvas[centerY + x][centerX + y] = PIXEL;
        if (centerX - x >= 0 && centerY + y < HEIGHT) canvas[centerY + y][centerX - x] = PIXEL;
        if (centerX - y >= 0 && centerY + x < HEIGHT) canvas[centerY + x][centerX - y] = PIXEL;
        if (centerX + x < WIDTH && centerY - y >= 0) canvas[centerY - y][centerX + x] = PIXEL;
        if (centerX + y < WIDTH && centerY - x >= 0) canvas[centerY - x][centerX + y] = PIXEL;
        if (centerX - x >= 0 && centerY - y >= 0) canvas[centerY - y][centerX - x] = PIXEL;
        if (centerX - y >= 0 && centerY - x >= 0) canvas[centerY - x][centerX - y] = PIXEL;

        y++;
        if (decisionOver2 <= 0) {
            decisionOver2 += 2 * y + 1; // Midpoint is inside the circle
        } else {
            x--;
            decisionOver2 += 2 * (y - x) + 1; // Midpoint is outside the circle
        }
    }
}

// Function to create a random design
void createRandomDesign(char canvas[HEIGHT][WIDTH]) {
    srand(time(0)); // Seed for random number generation
    int shapeType = rand() % 3; // Randomly choose a shape type
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    if (shapeType == 0) {
        drawRectangle(canvas, x, y, 5 + rand() % 6, 3 + rand() % 6); // Random rectangle
    } else if (shapeType == 1) {
        drawTriangle(canvas, x, y, 3 + rand() % 5); // Random triangle
    } else {
        drawCircle(canvas, x, y, 2 + rand() % 3); // Random circle
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];

    // Initialize the canvas
    initializeCanvas(canvas);
    
    // Create a random design on the canvas
    createRandomDesign(canvas);

    // Print the resulting pixel art
    printCanvas(canvas);

    return 0;
}