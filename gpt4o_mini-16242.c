//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 24
#define HEIGHT 12

typedef struct {
    int r; // Red color value
    int g; // Green color value
    int b; // Blue color value
} Color;

// Function to print a colored pixel
void printPixel(Color color) {
    printf("\033[38;2;%d;%d;%dm  ", color.r, color.g, color.b);
}

// Function to create the pixel art of a smiley face
void generateSmileyFace(Color canvas[HEIGHT][WIDTH]) {
    // Set background color
    Color black = {0, 0, 0};
    Color yellow = {255, 255, 0};
    Color blue = {0, 0, 255};
    Color white = {255, 255, 255};

    // Initialize canvas with black color
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = black;
        }
    }

    // Draw the smiley face
    for (int i = 5; i < 8; i++) {
        for (int j = 8; j < 16; j++) {
            canvas[i][j] = yellow; // Face
        }
    }

    // Eyes
    canvas[6][10] = blue;  // Left Eye
    canvas[6][13] = blue;  // Right Eye

    // Smile
    for (int j = 9; j < 15; j++) {
        canvas[9][j] = white; // Smile
    }
    
    // Smile curves
    canvas[8][9] = yellow;
    canvas[8][14] = yellow;
}

// Function to display canvas
void displayCanvas(Color canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printPixel(canvas[y][x]);
        }
        printf("\033[0m\n"); // Reset to default color
    }
}

int main() {
    Color canvas[HEIGHT][WIDTH]; // Create canvas

    // Generate smiley face
    generateSmileyFace(canvas);
    
    // Display the canvas
    displayCanvas(canvas);
    
    printf("\033[0m"); // Reset to default colors
    return 0;
}