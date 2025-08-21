//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

int board[ROWS][COLS];
int numDrops;

void initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
    numDrops = 0;
}

void drawBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
        return;
    }
    if (board[x][y] == 1) {
        board[x][y] = 0;
        numDrops++;
    } else if (board[x][y] == 0) {
        board[x][y] = 1;
        numDrops = 0;
    }
}

int main() {
    srand(time(NULL));
    initBoard();

    int x, y;
    for (int i = 0; i < DROPS; i++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        percolate(x, y);
    }

    drawBoard();

    return 0;
}