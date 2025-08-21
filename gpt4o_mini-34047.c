//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 7

// The pixel characters for drawing
const char EMPTY_PIXEL = ' ';
const char FILLED_PIXEL = '*';

void clearScreen() {
    printf("\033[H\033[J");  // ANSI escape code to clear terminal
}

void drawPixelArt(char art[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", art[i][j]);
        }
        printf("\n");
    }
}

void createSmileyFace(char art[HEIGHT][WIDTH]) {
    // Fill the pixel art with a smiley face pattern
    const char *smiley[HEIGHT] = {
        "          ",
        "  *   *   ",
        "          ",
        "    *     ",
        "  \\___/   ",
        "          ",
        "          "
    };

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art[i][j] = EMPTY_PIXEL; // Initialize with empty pixels
            if (smiley[i][j] == '*') {
                art[i][j] = FILLED_PIXEL; // Fill in the smiley face
            } else if (smiley[i][j] == '\\') {
                art[i][j] = '\\'; // Add the left side of mouth
            } else if (smiley[i][j] == '/') {
                art[i][j] = '/'; // Add the right side of mouth
            }
        }
    }
}

void animateSmileyFace(char art[HEIGHT][WIDTH]) {
    for (int i = 0; i < 5; i++) {
        clearScreen();
        drawPixelArt(art);
        printf("\nWave at your screen! 🌊\n");
        sleep(1); // Wait for a second
        clearScreen();
        printf("Ready to smile! 😀\n");
        sleep(1); // Wait for a second
    }
}

int main() {
    char smileyArt[HEIGHT][WIDTH];
    createSmileyFace(smileyArt);
    animateSmileyFace(smileyArt);

    printf("Thanks for watching! Remember, smiles are free! 😁\n");
    return 0;
}