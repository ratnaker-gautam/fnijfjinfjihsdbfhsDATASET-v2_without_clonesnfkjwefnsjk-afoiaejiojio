//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 32
#define HEIGHT 16

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char pixelChar) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = pixelChar;
    }
}

void randomPixelArt(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT * WIDTH / 4; i++) { // Draw 1/4 of the canvas
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        char pixelChar = (i % 3 == 0) ? '#' : (i % 3 == 1) ? '@' : '*';
        drawPixel(canvas, x, y, pixelChar);
    }
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

void clearScreen() {
    printf("\033[H\033[J");
}

void createAndDisplayArt() {
    char canvas[HEIGHT][WIDTH];
    initializeCanvas(canvas);
    randomPixelArt(canvas);
    clearScreen();
    printCanvas(canvas);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    while (1) {
        createAndDisplayArt();
        usleep(500000); // Pause for 0.5 seconds
    }
    return 0;
}