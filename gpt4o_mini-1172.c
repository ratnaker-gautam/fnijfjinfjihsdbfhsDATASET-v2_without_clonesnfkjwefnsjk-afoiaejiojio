//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 16
#define HEIGHT 16

void generateRandomArt(char canvas[HEIGHT][WIDTH]) {
    const char colors[] = {' ', '.', ':', '-', '=', '+', '*', '#', '%', '@'};
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Randomly choose a color character
            canvas[y][x] = colors[rand() % (sizeof(colors) - 1)];
        }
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

void drawBorder(char canvas[HEIGHT][WIDTH]) {
    for (int x = 0; x < WIDTH; x++) {
        canvas[0][x] = '#';
        canvas[HEIGHT - 1][x] = '#';
    }
    for (int y = 0; y < HEIGHT; y++) {
        canvas[y][0] = '#';
        canvas[y][WIDTH - 1] = '#';
    }
}

int main() {
    srand(time(NULL));
    
    char canvas[HEIGHT][WIDTH];

    // Initialize canvas with empty spaces
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }

    // Draw a border
    drawBorder(canvas);
    
    // Generate random pixel art 
    generateRandomArt(canvas);

    // Display the completed pixel art
    printCanvas(canvas);

    return 0;
}