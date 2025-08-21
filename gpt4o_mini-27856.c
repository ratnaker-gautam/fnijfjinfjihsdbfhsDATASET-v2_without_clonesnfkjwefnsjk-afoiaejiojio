//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 16

// Function prototypes
void generatePixelArt(char canvas[HEIGHT][WIDTH]);
void displayCanvas(char canvas[HEIGHT][WIDTH]);
void clearCanvas(char canvas[HEIGHT][WIDTH]);
void drawBorder(char canvas[HEIGHT][WIDTH]);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Create a canvas for pixel art
    char canvas[HEIGHT][WIDTH];
    
    // Clear the canvas before drawing
    clearCanvas(canvas);
    
    // Draw a border around the canvas
    drawBorder(canvas);

    // Generate pixel art and fill the canvas
    generatePixelArt(canvas);
    
    // Display the pixel art
    displayCanvas(canvas);
    
    return 0;
}

// Function to clear the canvas
void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

// Function to draw a border around the canvas
void drawBorder(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < WIDTH; i++) {
        canvas[0][i] = '#';
        canvas[HEIGHT - 1][i] = '#';
    }
    for (int i = 0; i < HEIGHT; i++) {
        canvas[i][0] = '#';
        canvas[i][WIDTH - 1] = '#';
    }
}

// Function to generate random pixel art
void generatePixelArt(char canvas[HEIGHT][WIDTH]) {
    for (int i = 1; i < HEIGHT - 1; i++) {
        for (int j = 1; j < WIDTH - 1; j++) {
            // Randomly choose between two colors: '.' and '*'
            canvas[i][j] = (rand() % 2) ? '.' : '*';
        }
    }
}

// Function to display the canvas
void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}