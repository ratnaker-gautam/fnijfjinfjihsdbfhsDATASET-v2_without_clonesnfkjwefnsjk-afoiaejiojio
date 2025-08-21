//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 32
#define HEIGHT 16

// Define colors
enum Color {
    BLACK = 0,
    WHITE = 1,
    RED = 2,
    GREEN = 3,
    BLUE = 4,
    YELLOW = 5,
    CYAN = 6,
    MAGENTA = 7,
};

// Define the pixel art structure
typedef struct {
    int canvas[HEIGHT][WIDTH];
} PixelArt;

// Function to initialize the pixel art canvas
void initCanvas(PixelArt *art) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art->canvas[i][j] = BLACK; // Fill the canvas with black
        }
    }
}

// Function to set a pixel color
void setPixel(PixelArt *art, int x, int y, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        art->canvas[y][x] = color;
    }
}

// Function to draw a filled rectangle
void drawRectangle(PixelArt *art, int x, int y, int width, int height, int color) {
    for (int i = y; i < y + height; i++) {
        for (int j = x; j < x + width; j++) {
            setPixel(art, j, i, color);
        }
    }
}

// Function to draw a pixel art smiley face
void drawSmiley(PixelArt *art) {
    // Draw face
    drawRectangle(art, 8, 4, 16, 8, YELLOW); // Face
    // Draw eyes
    setPixel(art, 12, 6, BLACK);           // Left Eye
    setPixel(art, 19, 6, BLACK);           // Right Eye
    // Draw mouth
    drawRectangle(art, 12, 10, 7, 1, BLACK); // Mouth
    setPixel(art, 12, 9, BLACK);           // Mouth Left
    setPixel(art, 18, 9, BLACK);           // Mouth Right
}

// Function to display the pixel art
void displayCanvas(const PixelArt *art) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (art->canvas[i][j]) {
                case BLACK:   printf("  "); break;
                case WHITE:   printf("██"); break;
                case RED:     printf("██"); break;
                case GREEN:   printf("██"); break;
                case BLUE:    printf("██"); break;
                case YELLOW:  printf("██"); break;
                case CYAN:    printf("██"); break;
                case MAGENTA: printf("██"); break;
                default:      printf("  "); break;
            }
        }
        printf("\n");
    }
}

// Main function
int main() {
    PixelArt art;
    initCanvas(&art);

    // Draw a smiley face pixel art
    drawSmiley(&art);

    // Display the generated pixel art
    displayCanvas(&art);

    return 0;
}