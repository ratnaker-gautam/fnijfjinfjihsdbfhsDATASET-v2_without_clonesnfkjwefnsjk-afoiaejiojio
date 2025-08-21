//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 16
#define PIXEL '#'
#define SPACE ' '

void initializeCanvas(char canvas[HEIGHT][WIDTH]);
void drawCanvas(char canvas[HEIGHT][WIDTH]);
void generatePixelArt(char canvas[HEIGHT][WIDTH]);
void clearCanvas(char canvas[HEIGHT][WIDTH]);

int main() {
    char canvas[HEIGHT][WIDTH];
    
    srand(time(NULL)); // Seed the random number generator

    clearCanvas(canvas);
    generatePixelArt(canvas);
    drawCanvas(canvas);

    return 0;
}

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            canvas[y][x] = SPACE; // Initialize canvas with spaces
        }
    }
}

void drawCanvas(char canvas[HEIGHT][WIDTH]) {
    printf("\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]); // Print each pixel
        }
        putchar('\n'); // New line for the next row
    }
}

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    initializeCanvas(canvas);
}

void generatePixelArt(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            // Randomized pattern creation
            if (rand() % 3 == 0) { // 1 in 3 chance to draw a pixel
                canvas[y][x] = PIXEL; // Mark pixel
            }
        }
    }
}