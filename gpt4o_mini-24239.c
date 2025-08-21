//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 10

void clearScreen() {
    // This function clears the terminal screen
    printf("\033[H\033[J");
}

void drawPixel(int x, int y, const char *color, const char *character) {
    // Move the cursor to the desired position (x, y)
    printf("\033[%d;%dH%s%s\033[0m", y, x, color, character);
}

void drawSmiley() {
    const char *yellow = "\033[33m"; // Yellow color
    const char *black = "\033[30m";  // Black color
    const char *white = "\033[37m";  // White color

    // Clear the screen before drawing
    clearScreen();

    // Draw face
    for (int y = 1; y <= HEIGHT; y++) {
        for (int x = 1; x <= WIDTH; x++) {
            if (x == 1 || x == WIDTH || y == 1 || y == HEIGHT) {
                drawPixel(x, y, yellow, "█");
            } else if ((x == 4 && y == 4) || (x == 7 && y == 4)) {
                drawPixel(x, y, black, "●"); // Eyes
            } else if (x >= 2 && x <= 8 && y == 7) {
                drawPixel(x, y, black, "▀"); // Smile
            } else {
                drawPixel(x, y, yellow, " "); // Empty space inside face
            }
        }
    }

    // Move the cursor out of bounds
    printf("\033[%d;%dH", HEIGHT + 1, 1);
}

int main() {
    drawSmiley();
    
    // Wait for a while before exiting
    printf("Press Enter to exit...");
    getchar();
    
    return 0;
}