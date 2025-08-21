//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

// Function to create a pixel art canvas and fill it with random colors
void generatePixelArt(char canvas[HEIGHT][WIDTH]) {
    const char colors[] = {'@', '#', '*', '+', '=', '-', '.', ' '};
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int colorIndex = rand() % (sizeof(colors) - 1);
            canvas[y][x] = colors[colorIndex];
        }
    }
}

// Function to print the pixel art canvas to the console
void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", canvas[y][x]);
        }
        printf("\n");
    }
}

// Function to draw a border around the canvas
void drawBorder(char canvas[HEIGHT][WIDTH]) {
    for (int x = 0; x < WIDTH; x++) {
        canvas[0][x] = '#';          // Top border
        canvas[HEIGHT - 1][x] = '#'; // Bottom border
    }
    for (int y = 0; y < HEIGHT; y++) {
        canvas[y][0] = '#';          // Left border
        canvas[y][WIDTH - 1] = '#';  // Right border
    }
}

// Function to add a simple shape (a rectangle)
void addRectangle(char canvas[HEIGHT][WIDTH], int startX, int startY, int width, int height, char symbol) {
    for (int y = startY; y < startY + height && y < HEIGHT - 1; y++) {
        for (int x = startX; x < startX + width && x < WIDTH - 1; x++) {
            canvas[y][x] = symbol;
        }
    }
}

// Function to fill a shape with a different symbol
void fillArea(char canvas[HEIGHT][WIDTH], int startX, int startY, char fillSymbol) {
    for (int y = startY; y < HEIGHT - 1; y++) {
        for (int x = startX; x < WIDTH - 1; x++) {
            if (canvas[y][x] != '#') {
                canvas[y][x] = fillSymbol;
            }
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a canvas
    char canvas[HEIGHT][WIDTH];
    
    // Initialize the canvas with empty spaces
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }

    // Generate pixel art
    generatePixelArt(canvas);
    
    // Draw border
    drawBorder(canvas);
    
    // Add a colorful rectangle
    addRectangle(canvas, 5, 5, 10, 4, '*');
    
    // Fill the inner area of the rectangle
    fillArea(canvas, 5 + 1, 5 + 1, '+');
    
    // Print the pixel art canvas
    printf("Generated Pixel Art:\n");
    printCanvas(canvas);

    // Add some randomness with different shapes
    for (int shapeCount = 0; shapeCount < 3; shapeCount++) {
        int randomX = rand() % (WIDTH - 5);
        int randomY = rand() % (HEIGHT - 5);
        int randomWidth = rand() % 5 + 3;  // Random width from 3 to 7
        int randomHeight = rand() % 5 + 3; // Random height from 3 to 7
        addRectangle(canvas, randomX, randomY, randomWidth, randomHeight, '@');
    }
    
    // Print the final pixel art canvas
    printf("\nFinal Pixel Art with Random Shapes:\n");
    printCanvas(canvas);

    return 0;
}