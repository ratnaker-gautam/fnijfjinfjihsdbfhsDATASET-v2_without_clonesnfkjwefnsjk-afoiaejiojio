//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20

// Function prototypes
void initializeCanvas(char canvas[HEIGHT][WIDTH]);
void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char ch);
void displayCanvas(char canvas[HEIGHT][WIDTH]);
void generateRandomArt(char canvas[HEIGHT][WIDTH]);

int main() {
    char canvas[HEIGHT][WIDTH];
    srand(time(NULL));  // Seed the random number generator

    initializeCanvas(canvas);
    generateRandomArt(canvas);
    printf("Generated Pixel Art:\n");
    displayCanvas(canvas);

    return 0;
}

// Function to initialize the canvas with blank spaces
void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

// Function to draw a pixel on the canvas
void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char ch) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = ch;
    }
}

// Function to display the entire canvas
void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');  // Newline after each row
    }
}

// Function to generate random pixel art on the canvas
void generateRandomArt(char canvas[HEIGHT][WIDTH]) {
    const char characters[] = {'*', '#', '@', '%', '$', '&', 'o'};
    int numPixels = (WIDTH * HEIGHT) / 5;  // Draw 20% of the canvas

    for (int i = 0; i < numPixels; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        char ch = characters[rand() % (sizeof(characters) / sizeof(characters[0]))];
        drawPixel(canvas, x, y, ch);
    }
}