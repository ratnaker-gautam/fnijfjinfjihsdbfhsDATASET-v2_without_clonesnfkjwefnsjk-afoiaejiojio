//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 32
#define HEIGHT 16
#define PIXEL '█'
#define BG ' '

void clearScreen() {
    // Unix-based system command to clear the terminal screen
    printf("\033[H\033[J");
}

void drawSquare(int x, int y, int size, char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (x + i < HEIGHT && y + j < WIDTH) {
                canvas[x + i][y + j] = PIXEL;
            }
        }
    }
}

void drawCircle(int cx, int cy, int radius, char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y <= 2 * radius; y++) {
        for (int x = 0; x <= 2 * radius; x++) {
            int dx = radius - x; // horizontal distance from the center
            int dy = radius - y; // vertical distance from the center
            if ((dx * dx + dy * dy) <= (radius * radius)) {
                if ((cx + dx) < HEIGHT && (cy + dy) < WIDTH) {
                    canvas[cx + dx][cy + dy] = PIXEL;
                }
                if ((cx + dx) < HEIGHT && (cy - dy) >= 0) {
                    canvas[cx + dx][cy - dy] = PIXEL;
                }
                if ((cx - dx) >= 0 && (cy + dy) < WIDTH) {
                    canvas[cx - dx][cy + dy] = PIXEL;
                }
                if ((cx - dx) >= 0 && (cy - dy) >= 0) {
                    canvas[cx - dx][cy - dy] = PIXEL;
                }
            }
        }
    }
}

void drawStar(int cx, int cy, char canvas[HEIGHT][WIDTH]) {
    // Simple star shape defined by its arms
    int arm_length = 2;
    for (int i = -arm_length; i <= arm_length; i++) {
        if (cx + i >= 0 && cx + i < HEIGHT) {
            canvas[cx + i][cy] = PIXEL; // horizontal
        }
        if (cy + i >= 0 && cy + i < WIDTH) {
            canvas[cx][cy + i] = PIXEL; // vertical
        }
    }
    canvas[cx - 1][cy + 1] = PIXEL; // diagonal
    canvas[cx - 1][cy - 1] = PIXEL; // diagonal
    canvas[cx + 1][cy + 1] = PIXEL; // diagonal
    canvas[cx + 1][cy - 1] = PIXEL; // diagonal
}

void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", canvas[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    
    // Initialize the canvas
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = BG;
        }
    }

    clearScreen();

    // Create a pixel art scene
    drawSquare(2, 2, 4, canvas);
    drawCircle(10, 10, 5, canvas);
    drawStar(4, 24, canvas);
    
    // Display the canvas with pixel art
    displayCanvas(canvas);

    // Keeping the console open for a moment
    sleep(5);
    
    return 0;
}