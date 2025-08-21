//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20

void clearScreen() {
    // Clear the terminal screen.
    printf("\033[H\033[J");
}

void drawPixelArt(char art[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (art[i][j] == '#') {
                printf("\033[1;32m#\033[0m"); // Green pixel
            } else if (art[i][j] == '.') {
                printf("\033[1;34m.\033[0m"); // Blue pixel
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n");
    }
}

void generateArt(char art[HEIGHT][WIDTH]) {
    memset(art, ' ', sizeof(char) * HEIGHT * WIDTH);
    
    // Create a simple heart shape as pixel art
    for (int i = 5; i < 10; i++) {
        art[5][i] = '#';
        art[5][WIDTH - i - 1] = '#';
    }
    
    art[6][4] = '#';
    art[6][5] = '#';
    art[6][WIDTH - 5] = '#';
    art[6][WIDTH - 6] = '#';
    
    for (int i = 7; i < 10; i++) {
        art[i][3] = '#';
        art[i][WIDTH - 4] = '#';
    }

    art[8][2] = '#';
    art[8][WIDTH - 3] = '#';
    
    art[9][1] = '#';
    art[9][WIDTH - 2] = '#';
    
    art[9][0] = '#';
    art[9][WIDTH - 1] = '#';
}

int main() {
    // Define the pixel art array.
    char art[HEIGHT][WIDTH];

    // Generate our pixel art!
    generateArt(art);

    // Main loop to display art.
    while (1) {
        clearScreen();
        drawPixelArt(art);
        usleep(500000);  // Sleep for half a second.
    }

    return 0;
}