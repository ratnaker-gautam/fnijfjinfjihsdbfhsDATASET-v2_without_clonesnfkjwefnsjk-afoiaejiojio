//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 16
#define HEIGHT 16

typedef enum { EMPTY, PIXEL } PixelType;

typedef struct {
    PixelType type;
    char color; // Using a char to represent color, e.g. 'R' for Red
} Pixel;

Pixel canvas[HEIGHT][WIDTH];

// Function to initialize the pixel canvas
void initializeCanvas() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j].type = EMPTY;
            canvas[i][j].color = ' ';
        }
    }
}

// Function to draw a pixel on the canvas
void drawPixel(int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x].type = PIXEL;
        canvas[y][x].color = color;
    }
}

// Function to print the pixel canvas to console
void printCanvas() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (canvas[i][j].type == PIXEL) {
                printf("%c ", canvas[i][j].color);
            } else {
                printf(". "); // Representing empty space
            }
        }
        printf("\n");
    }
}

// Function to generate random pixel art
void generateRandomArt() {
    char colors[] = { 'R', 'G', 'B', 'Y', 'C', 'M', 'W' }; // Red, Green, Blue, Yellow, Cyan, Magenta, White
    srand(time(NULL));
    
    for (int i = 0; i < (WIDTH * HEIGHT) / 4; i++) { // Filling 1/4 of the canvas with random pixels
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        char color = colors[rand() % (sizeof(colors) / sizeof(colors[0]))];
        drawPixel(x, y, color);
    }
}

// Main entry point
int main() {
    printf("Pixel Art Generator\n");
    printf("--------------------\n");
    
    initializeCanvas();
    generateRandomArt();
    printCanvas();

    return 0;
}