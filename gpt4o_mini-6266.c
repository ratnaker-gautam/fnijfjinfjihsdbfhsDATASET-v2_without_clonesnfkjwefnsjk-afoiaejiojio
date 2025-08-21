//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 15

void drawCastle(char canvas[HEIGHT][WIDTH]) {
    // Fill the canvas with spaces
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
    
    // Draw the towers
    for (int y = 1; y < 8; y++) {
        canvas[HEIGHT - y][5] = '|';  // Left tower
        canvas[HEIGHT - y][WIDTH - 6] = '|';  // Right tower
    }
    
    // Draw the castle walls
    for (int x = 5; x < WIDTH - 5; x++) {
        canvas[HEIGHT - 8][x] = '_';  // Wall top
        canvas[HEIGHT - 7][x] = '|';  // Wall below the top
    }
    
    // Draw the flag on the castle
    canvas[HEIGHT - 9][6] = '^';
    canvas[HEIGHT - 10][5] = ' ';
    canvas[HEIGHT - 10][6] = 'F';
    
    // Draw the entrance
    canvas[HEIGHT - 6][WIDTH / 2] = ' ';
    canvas[HEIGHT - 6][WIDTH / 2 - 1] = '_';
    canvas[HEIGHT - 6][WIDTH / 2 + 1] = '_';
    
    // Draw the base of the castle
    for (int x = 5; x < WIDTH - 5; x++) {
        canvas[HEIGHT - 5][x] = '_';  // Base
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

void delay(int seconds) {
    sleep(seconds);
}

int main() {
    char canvas[HEIGHT][WIDTH];
    int repeat = 5; // Repeat the drawing a specific number of times

    for (int i = 0; i < repeat; i++) {
        drawCastle(canvas);
        printCanvas(canvas);
        delay(1);
        // Clear the screen
        printf("\033[H\033[J");
    }

    return 0;
}