//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40

void clearScreen() {
    printf("\033[H\033[J");
}

void setColor(int color) {
    printf("\033[38;5;%dm", color);
}

void resetColor() {
    printf("\033[0m");
}

void drawPixelArt() {
    int art[HEIGHT][WIDTH];
    // Seed for random color generation
    srand(time(NULL));

    // Fill the art array with random colors representing a rainbow
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            art[y][x] = rand() % 7 + 1; // Colors from 1 to 7
        }
    }

    // Draw the generated pixel art
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            setColor(art[y][x] + 40); // Set background color using ANSI codes
            printf("  "); // Print a block
        }
        resetColor(); // Reset color after each row
        printf("\n");
    }
}

int main() {
    clearScreen();
    printf("Welcome to the Pixel Art Generator!\n");
    printf("Press Ctrl+C to exit the program.\n\n");

    while (1) {
        drawPixelArt();
        sleep(1); // Refresh the art every second
    }

    return 0;
}