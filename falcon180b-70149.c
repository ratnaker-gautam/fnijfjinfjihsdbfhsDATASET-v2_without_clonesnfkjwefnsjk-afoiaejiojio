//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

// Function to generate a random color
int randomColor() {
    return rand() % 16777216;
}

// Function to draw a pixel
void drawPixel(int x, int y, int color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        printf("\033[38;2;%06X;%d;%d;%dm ", color, x, y, 0);
    }
}

int main() {
    srand(time(NULL));

    // Initialize the screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            drawPixel(x, y, 0);
        }
    }

    // Create a shape
    for (int i = 0; i < 10; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int color = randomColor();
        drawPixel(x, y, color);
        for (int j = 0; j < 5; j++) {
            int nx = x + rand() % 10 - 5;
            int ny = y + rand() % 10 - 5;
            drawPixel(nx, ny, color);
        }
    }

    // Add some noise
    for (int i = 0; i < 1000; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        int color = randomColor();
        drawPixel(x, y, color);
    }

    printf("\033[0m");

    return 0;
}