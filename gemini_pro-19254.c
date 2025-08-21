//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

char art[HEIGHT][WIDTH];

void clearArt() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            art[i][j] = ' ';
        }
    }
}

void printArt() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", art[i][j]);
        }
        printf("\n");
    }
}

void drawRomeo() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                art[i][j] = '-';
            } else if (j == 0 || j == WIDTH - 1) {
                art[i][j] = '|';
            } else if (i == HEIGHT / 2) {
                art[i][j] = 'R';
            }
        }
    }
}

void drawJuliet() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                art[i][j] = '_';
            } else if (j == 0 || j == WIDTH - 1) {
                art[i][j] = '|';
            } else if (i == HEIGHT / 2) {
                art[i][j] = 'J';
            }
        }
    }
}

void drawHeart() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if ((i - HEIGHT / 2) * (i - HEIGHT / 2) + (j - WIDTH / 2) * (j - WIDTH / 2) <= HEIGHT * HEIGHT / 4) {
                art[i][j] = '*';
            }
        }
    }
}

void drawScene() {
    clearArt();
    drawRomeo();
    drawJuliet();
    drawHeart();
}

int main() {
    drawScene();
    printArt();
    return 0;
}