//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PIXEL '#'
#define EMPTY ' '

void generatePixelArt(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Randomly decide whether to fill the pixel or leave it empty
            canvas[y][x] = (rand() % 2) ? PIXEL : EMPTY;
        }
    }
}

void printPixelArt(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = EMPTY;
        }
    }
}

void createRainbowPattern(char canvas[HEIGHT][WIDTH]) {
    const char *colors[7] = { "#", "*", "o", "=", "+", "%", "@" };
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Use colors based on row index
            canvas[y][x] = colors[y % 7][0];
        }
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];

    // Seed random number generator
    srand(time(NULL));

    // Generate pixel art
    printf("Generating random pixel art...\n");
    generatePixelArt(canvas);
    printPixelArt(canvas);

    // Clear the canvas and create a rainbow pattern
    clearCanvas(canvas);
    printf("\nCreating a rainbow pattern...\n");
    createRainbowPattern(canvas);
    printPixelArt(canvas);

    return 0;
}