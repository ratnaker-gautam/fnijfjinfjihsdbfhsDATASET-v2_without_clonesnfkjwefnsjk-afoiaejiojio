//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

int board[ROWS][COLS];
int nextBoard[ROWS][COLS];

void initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j]) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < ROWS && y + j >= 0 && y + j < COLS)) {
                count += board[x + i][y + j];
            }
        }
    }
    nextBoard[x][y] = count;
}

void updateBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = nextBoard[i][j];
            if (board[i][j]) {
                if (neighbors < 2) {
                    nextBoard[i][j] = 0;
                } else if (neighbors > 3) {
                    nextBoard[i][j] = 0;
                } else {
                    nextBoard[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    nextBoard[i][j] = 1;
                } else {
                    nextBoard[i][j] = 0;
                }
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = nextBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    while (1) {
        printBoard();
        updateBoard();
        usleep(100000);
    }
    return 0;
}