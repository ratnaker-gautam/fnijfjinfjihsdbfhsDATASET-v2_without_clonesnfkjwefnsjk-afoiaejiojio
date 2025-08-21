//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

// Define colors
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4
#define YELLOW 5
#define MAGENTA 6
#define CYAN 7

// Function to set a pixel
void setPixel(int x, int y, int color) {
    printf("\033[48;2;%d;%d;%dm ", color, color, color);
    printf("\033[%d;%dH ", y, x);
}

// Function to generate random color
int getRandomColor() {
    return rand() % 7;
}

// Function to generate fractal image
void generateFractal(int x, int y, int size, int depth) {
    if (depth == 0) {
        setPixel(x, y, getRandomColor());
    } else {
        int newSize = size / 2;
        for (int i = 0; i < 4; i++) {
            generateFractal(x + newSize * i, y + newSize * i, newSize, depth - 1);
        }
    }
}

int main() {
    srand(time(NULL));

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            generateFractal(x, y, HEIGHT, 5);
        }
    }

    return 0;
}