//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define EMPTY ' '
#define MAX_COLOR 7

// Define colors
const char* colors[] = {
    "\033[0;30m", // Black
    "\033[0;31m", // Red
    "\033[0;32m", // Green
    "\033[0;33m", // Yellow
    "\033[0;34m", // Blue
    "\033[0;35m", // Magenta
    "\033[0;36m", // Cyan
    "\033[0;37m", // White
};

void clearScreen() {
    printf("\033[H\033[J");
}

void drawCanvas(char canvas[HEIGHT][WIDTH]) {
    clearScreen();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (canvas[i][j] != EMPTY) {
                printf("%s%c\033[0m", colors[canvas[i][j] % MAX_COLOR], '*');
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = EMPTY;
        }
    }
}

void generateRandomArt(char canvas[HEIGHT][WIDTH], int artCount) {
    for (int i = 0; i < artCount; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int colorIndex = rand() % MAX_COLOR;
        canvas[y][x] = colorIndex; // Assign color to a random pixel
    }
}

void generatePatterns(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Create a wave pattern
            if (y % 2 == 0 && x % 3 == 0) {
                canvas[y][x] = (y / 2 + x / 3) % MAX_COLOR;
            }
        }
    }
}

void drawBorder(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < WIDTH; i++) {
        canvas[0][i] = 5;   // Top border
        canvas[HEIGHT-1][i] = 5; // Bottom border
    }
    for (int i = 0; i < HEIGHT; i++) {
        canvas[i][0] = 5;   // Left border
        canvas[i][WIDTH-1] = 5; // Right border
    }
}

int main() {
    srand(time(NULL));
    char canvas[HEIGHT][WIDTH];

    initializeCanvas(canvas);
    drawBorder(canvas);
    generatePatterns(canvas);
    generateRandomArt(canvas, 100);

    while (1) {
        drawCanvas(canvas);
        usleep(500000); // Delay for visibility
        generateRandomArt(canvas, 50); // Add more random colors
    }

    return 0;
}