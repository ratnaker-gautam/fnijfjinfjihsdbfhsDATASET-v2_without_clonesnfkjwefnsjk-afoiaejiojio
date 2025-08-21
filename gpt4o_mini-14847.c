//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20

void clearCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void drawMountain(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT / 2; i++) {
        for (int j = WIDTH / 4 - i; j <= WIDTH / 4 + i; j++) {
            if (j < WIDTH) {
                canvas[i][j] = '^';
            }
        }
    }
}

void drawSun(char canvas[HEIGHT][WIDTH]) {
    for (int i = 5; i < 7; i++) {
        for (int j = 5; j < 9; j++) {
            if (j < WIDTH && i < HEIGHT) {
                canvas[i][j] = 'O';
            }
        }
    }
}

void drawTree(char canvas[HEIGHT][WIDTH], int x, int y) {
    // Draw tree leaves
    canvas[y][x] = 'T';
    canvas[y - 1][x - 1] = '*';
    canvas[y - 1][x] = '*';
    canvas[y - 1][x + 1] = '*';
    // Draw tree trunk
    if (y < HEIGHT - 1) {
        canvas[y + 1][x] = '|';
    }
}

void drawScene(char canvas[HEIGHT][WIDTH]) {
    drawMountain(canvas);
    drawSun(canvas);
    
    // Draw some trees
    drawTree(canvas, 10, 15);
    drawTree(canvas, 20, 17);
    drawTree(canvas, 30, 16);
    drawTree(canvas, 15, 18);
}

void printCanvas(char canvas[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];

    clearCanvas(canvas);
    drawScene(canvas);
    printCanvas(canvas);

    return 0;
}