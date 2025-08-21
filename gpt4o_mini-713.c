//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    }
}

void generateRandomArt(char canvas[HEIGHT][WIDTH]) {
    int numPixels = (WIDTH * HEIGHT) / 10; // Choose how dense the art will be

    for (int i = 0; i < numPixels; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        char color = (rand() % 6) + 65; // Randomly pick ASCII characters A to F
        drawPixel(canvas, x, y, color);
    }
}

void createCircle(char canvas[HEIGHT][WIDTH], int centerX, int centerY, int radius, char color) {
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {
            if (x * x + y * y <= radius * radius) {
                drawPixel(canvas, centerX + x, centerY + y, color);
            }
        }
    }
}

void createSquare(char canvas[HEIGHT][WIDTH], int topLeftX, int topLeftY, int size, char color) {
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            drawPixel(canvas, topLeftX + x, topLeftY + y, color);
        }
    }
}

void createGradient(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            char color = (65 + (x + y) % 6); // Creates a gradient effect using ASCII A to F
            drawPixel(canvas, x, y, color);
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    srand(time(NULL)); // Seed for randomness

    initializeCanvas(canvas);

    // Generate random pixel art
    generateRandomArt(canvas);

    // Create additional shapes
    createCircle(canvas, 20, 10, 5, 'C'); // C for Circle
    createSquare(canvas, 5, 5, 4, 'S'); // S for Square

    // Output gradient
    createGradient(canvas);

    // Display the generated pixel art
    displayCanvas(canvas);

    return 0;
}