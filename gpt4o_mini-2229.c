//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 16
#define HEIGHT 16

// Define the colors
#define BLACK ' '
#define WHITE '#'

// Function to create a pixel art pattern
void createPixelArt(char canvas[HEIGHT][WIDTH]) {
    // Initialize the canvas with black (empty space)
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = BLACK;
        }
    }

    // Draw a simple heart shape
    // Heart coordinates (x, y) filled with white
    canvas[5][6] = WHITE; canvas[5][7] = WHITE; 
    canvas[5][8] = WHITE; canvas[5][9] = WHITE;
    canvas[6][5] = WHITE; canvas[6][10] = WHITE;
    canvas[7][4] = WHITE; canvas[7][11] = WHITE;
    canvas[8][3] = WHITE; canvas[8][12] = WHITE;
    canvas[9][2] = WHITE; canvas[9][13] = WHITE;
    canvas[10][1] = WHITE; canvas[10][14] = WHITE;
    canvas[11][0] = WHITE; canvas[11][15] = WHITE;
    canvas[10][1] = WHITE; canvas[10][14] = WHITE;
    canvas[9][2] = WHITE; canvas[9][13] = WHITE;
    canvas[8][3] = WHITE; canvas[8][12] = WHITE;
    canvas[7][4] = WHITE; canvas[7][11] = WHITE; 
    canvas[6][5] = WHITE; canvas[6][10] = WHITE;
    canvas[5][6] = WHITE; canvas[5][9] = WHITE;
}

// Function to display the pixel art
void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];

    // Create pixel art
    createPixelArt(canvas);

    // Display the pixel art
    displayCanvas(canvas);

    return 0;
}