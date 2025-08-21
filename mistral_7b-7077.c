//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

// Define rainbow colors
const int RAINBOW_COLORS[] = {0xFF0000, 0xFFA500, 0xFFE4B5, 0x00FFFF, 0x0000FF, 0x4B0082, 0x9400D3};

// Structure for pixel data
typedef struct {
    int r;
    int g;
    int b;
} Pixel;

// Function to generate random number within range
int randRange(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to initialize pixel array with random colors
void initPixelArt(Pixel art[][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art[i][j].r = RAINBOW_COLORS[randRange(0, 6)];
            art[i][j].g = RAINBOW_COLORS[randRange(0, 6)];
            art[i][j].b = RAINBOW_COLORS[randRange(0, 6)];
        }
    }
}

// Function to print pixel art in terminal
void printPixelArt(Pixel art[][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("\033[38;5;%dm%d ", art[i][j].r / 16, j);
            printf("\033[38;5;%dm%d ", art[i][j].g / 16, j);
            printf("\033[38;5;%dm\033[K", art[i][j].b / 16, i);
        }
        printf("\n");
    }
}

int main() {
    Pixel pixelArt[HEIGHT][WIDTH];

    // Initialize pixel art with random colors
    initPixelArt(pixelArt);

    // Print generated pixel art in terminal
    printPixelArt(pixelArt);

    return 0;
}