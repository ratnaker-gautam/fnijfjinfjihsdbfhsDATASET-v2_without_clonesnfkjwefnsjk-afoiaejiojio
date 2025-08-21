//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 50
#define DROPS 1000

int board[HEIGHT][WIDTH];
int top[HEIGHT];
int bottom[HEIGHT];

void initBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        top[i] = -1;
        bottom[i] = -1;
    }

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }
}

void addDrop(int x, int y) {
    board[y][x] = 1;

    if (y > 0 && board[y - 1][x] == 0) {
        top[y] = x;
    }

    if (y < HEIGHT - 1 && board[y + 1][x] == 0) {
        bottom[y] = x;
    }
}

void percolate() {
    for (int i = 0; i < HEIGHT; i++) {
        if (top[i]!= -1 && bottom[i]!= -1) {
            for (int j = top[i]; j <= bottom[i]; j++) {
                board[i][j] = 1;
            }
        }
    }
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    initBoard();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;

        if (board[y][x] == 0) {
            addDrop(x, y);
        }
    }

    percolate();

    printBoard();

    return 0;
}