//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

void drawPixelArt(char art[HEIGHT][WIDTH]);
void clearScreen();
void createArt(char art[HEIGHT][WIDTH]);

int main() {
    // Initialize a grateful pixel art
    char pixelArt[HEIGHT][WIDTH];

    // Create art
    createArt(pixelArt);

    // Clear the screen and draw the pixel art
    clearScreen();
    drawPixelArt(pixelArt);

    return 0;
}

void createArt(char art[HEIGHT][WIDTH]) {
    // Fill art with empty spaces
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            art[y][x] = ' ';
        }
    }
    
    // Create a simple grateful pixel art illustration
    // Drawing a heart symbol as an example
    art[2][5] = '*';
    art[2][6] = '*';
    art[3][4] = '*';
    art[3][7] = '*';
    art[4][3] = '*';
    art[4][8] = '*';
    art[5][2] = '*';
    art[5][3] = '*';
    art[5][4] = '*';
    art[5][5] = '*';
    art[5][6] = '*';
    art[5][7] = '*';
    art[5][8] = '*';
    art[6][3] = '*';
    art[6][4] = '*';
    art[6][5] = '*';
    art[6][6] = '*';
    art[7][4] = '*';

    // Adding some text for gratitude
    art[8][3] = 'G';
    art[8][4] = 'r';
    art[8][5] = 'a';
    art[8][6] = 't';
    art[8][7] = 'i';
    art[8][8] = 't';
    art[8][9] = 'u';
    art[8][10] = 'd';
    art[8][11] = 'e';
}

void drawPixelArt(char art[HEIGHT][WIDTH]) {
    // Print each row of the pixel art
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            putchar(art[y][x]);
        }
        putchar('\n');
    }
}

void clearScreen() {
    // Clear the console screen (Linux/Unix)
    // The clear command works in most terminal environments
    if (system("clear") == -1) {
        perror("Clear screen failed");
    }
    usleep(500000); // Pause for visibility
}