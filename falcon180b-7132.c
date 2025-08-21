//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40
#define DROPS 1000

int board[ROWS][COLS]; // the board
int drops; // number of drops
int top; // top of the board
int bottom; // bottom of the board

void initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
    drops = 0;
    top = 0;
    bottom = ROWS - 1;
}

void drawBoard() {
    for (int i = top; i <= bottom; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;
    for (int i = top; i <= bottom; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                count++;
                board[i][j] = 0;
            }
        }
    }
    if (count > 0) {
        for (int i = top; i <= bottom; i++) {
            for (int j = 0; j < COLS; j++) {
                if (board[i][j] == 0 && rand() % 2 == 1) {
                    board[i][j] = 1;
                }
            }
        }
        drops++;
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    while (drops < DROPS) {
        drawBoard();
        percolate();
    }
    return 0;
}