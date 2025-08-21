//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define COLOR_COUNT 8

// Struct to hold color information
typedef struct {
    char representation;
    char name[10];
    int r;
    int g;
    int b;
} Color;

// Define a palette of colors
Color palette[COLOR_COUNT] = {
    {' ', "BLACK", 0, 0, 0},
    {'#', "WHITE", 255, 255, 255},
    {'*', "RED", 255, 0, 0},
    {'@', "GREEN", 0, 255, 0},
    {'%', "BLUE", 0, 0, 255},
    {'&', "CYAN", 0, 255, 255},
    {'$', "MAGENTA", 255, 0, 255},
    {'!', "YELLOW", 255, 255, 0}
};

// Function to initialize the canvas
void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

// Function to draw a pixel with a specified character
void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char ch) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = ch;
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

// Function to generate a random pixel art design
void generateArt(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < 100; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int colorIndex = rand() % COLOR_COUNT;
        drawPixel(canvas, x, y, palette[colorIndex].representation);
    }
}

// Function to display the color palette
void displayPalette() {
    printf("Color Palette:\n");
    for (int i = 0; i < COLOR_COUNT; i++) {
        printf("Character: %c, Color: %s (%d, %d, %d)\n",
               palette[i].representation, palette[i].name,
               palette[i].r, palette[i].g, palette[i].b);
    }
}

// Main function
int main() {
    char canvas[HEIGHT][WIDTH];
    srand((unsigned int)time(NULL)); // Seed the random number generator

    initializeCanvas(canvas);
    generateArt(canvas);

    displayPalette();
    printf("\nGenerated Pixel Art:\n");
    printCanvas(canvas);

    return 0;
}