//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void drawPixel(char canvas[HEIGHT][WIDTH], int x, int y, char color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = color;
    }
}

void renderCanvas(char canvas[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c%c", canvas[i][j], canvas[i][j] == ' ' ? ' ' : 'X');
        }
        printf("\n");
    }
}

void generateRandomArt(char canvas[HEIGHT][WIDTH], int pixelCount) {
    for (int i = 0; i < pixelCount; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        char color = 'A' + (rand() % 26); // Random character from A-Z
        drawPixel(canvas, x, y, color);
    }
}

void drawFrame(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < WIDTH; i++) {
        drawPixel(canvas, i, 0, '#');            // Top border
        drawPixel(canvas, i, HEIGHT - 1, '#');   // Bottom border
    }
    for (int i = 0; i < HEIGHT; i++) {
        drawPixel(canvas, 0, i, '#');            // Left border
        drawPixel(canvas, WIDTH - 1, i, '#');    // Right border
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];

    srand(time(NULL)); // Seed for random number generation

    initializeCanvas(canvas);
    generateRandomArt(canvas, 50); // Generate random pixel art
    drawFrame(canvas);               // Draw frame around the art
    renderCanvas(canvas);            // Render final canvas

    printf("Press Enter to exit...");
    getchar(); // Wait for user input
    return 0;
}