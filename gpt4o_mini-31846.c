//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 20
#define HEIGHT 10

void drawPixel(int x, int y, char canvas[HEIGHT][WIDTH], char ch) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = ch;
    }
}

void initializeCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

void drawSmileyFace(char canvas[HEIGHT][WIDTH]) {
    // Draw face outline
    for (int y = 2; y <= 7; y++) {
        for (int x = 1; x <= 18; x++) {
            if (y == 2 && (x == 1 || x == 18)) {
                drawPixel(x, y, canvas, '*'); // corners
            } else if ((y == 7) && (x >= 1 && x <= 18)) {
                drawPixel(x, y, canvas, '*'); // bottom line
            } else if ((x == 1 || x == 18) && (y >= 3 && y <= 7)) {
                drawPixel(x, y, canvas, '*'); // side lines
            } else if ((x == 9 || x == 10) && (y == 4)) {
                drawPixel(x, y, canvas, 'o'); // eyes
            } else if (y == 6 && (x >= 7 && x <= 12)) {
                drawPixel(x, y, canvas, '_'); // mouth
            }
        }
    }
}

void displayCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];

    initializeCanvas(canvas);
    drawSmileyFace(canvas);
    
    printf("Here is your Pixel Art Smiley Face:\n\n");
    displayCanvas(canvas);

    return 0;
}