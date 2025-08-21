//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 50
#define HEIGHT 20

// Function to create an empty canvas
void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

// Function to set a pixel on the canvas
void setPixel(char canvas[HEIGHT][WIDTH], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    }
}

// Function to draw a rectangle
void drawRectangle(char canvas[HEIGHT][WIDTH], int x, int y, int width, int height, char color) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            setPixel(canvas, x + j, y + i, color);
        }
    }
}

// Function to draw a smiley face
void drawSmiley(char canvas[HEIGHT][WIDTH]) {
    // Draw face
    drawRectangle(canvas, 15, 5, 20, 10, 'O');
    
    // Draw eyes
    setPixel(canvas, 20, 7, 'X');
    setPixel(canvas, 30, 7, 'X');
    
    // Draw mouth
    for (int i = 0; i < 5; i++) {
        setPixel(canvas, 20 + i, 10, '-'); // Mouth line
    }
    setPixel(canvas, 21, 11, '_'); // Mouth base
}

// Function to display the canvas
void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

// Function to clear the terminal screen
void clearScreen() {
    // ANSI escape code to clear the terminal
    printf("\033[H\033[J");
}

int main() {
    char canvas[HEIGHT][WIDTH];
    
    initializeCanvas(canvas);
    drawSmiley(canvas);
    
    clearScreen();
    displayCanvas(canvas);
    
    printf("\nPress ENTER to exit...\n");
    getchar(); // Wait for user input before exiting
    return 0;
}