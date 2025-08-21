//Falcon-180B DATASET v1.0 Category: Space Invaders Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 80
#define DELAY 100000

// Define the color codes
#define BLACK 0
#define WHITE 1
#define RED 2

void init(char *screen[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            screen[i][j] = BLACK;
        }
    }
}

void draw(char *screen[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c", screen[i][j]);
        }
        printf("\n");
    }
}

void move(char *screen[ROWS][COLS], int x, int y, int dx, int dy) {
    int nx, ny;
    if (x + dx < 0 || x + dx >= COLS || y + dy < 0 || y + dy >= ROWS) {
        return;
    }
    nx = x + dx;
    ny = y + dy;
    if (screen[ny][nx] == BLACK) {
        screen[y][x] = BLACK;
        screen[ny][nx] = WHITE;
    }
}

int main() {
    srand(time(NULL));
    char screen[ROWS][COLS];
    init(screen);
    int shipx = (int) (rand() % COLS);
    int shipy = ROWS - 1;
    screen[shipy][shipx] = RED;
    int score = 0;
    int level = 1;
    while (1) {
        move(screen, shipx, shipy, 0, -1);
        draw(screen);
        usleep(DELAY);
        if (shipy == 0) {
            printf("Game Over!\n");
            break;
        }
        if (score >= 10) {
            level++;
            score = 0;
        }
        score++;
    }
    return 0;
}