//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000

int board[HEIGHT][WIDTH];
int count = 0;

void initBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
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

int isValid(int x, int y) {
    return x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH;
}

void percolate(int x, int y) {
    if (board[x][y] == 1) {
        board[x][y] = 2;
        count++;
    } else if (board[x][y] == 0) {
        board[x][y] = 1;
    }
}

int main() {
    srand(time(0));
    initBoard();

    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;

        if (isValid(x, y)) {
            percolate(x, y);
        }
    }

    printBoard();

    return 0;
}