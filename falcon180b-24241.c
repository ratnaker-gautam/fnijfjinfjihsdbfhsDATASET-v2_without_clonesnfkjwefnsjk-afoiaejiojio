//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBOURS 8

int board[ROWS][COLS];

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
            printf("%c ", board[i][j] + '0');
        }
        printf("\n");
    }
}

void countNeighbours(int x, int y, int count[NEIGHBOURS]) {
    for (int i = 0; i < NEIGHBOURS; i++) {
        int nx = x - 1 + 2 * (i / 3);
        int ny = y - 1 + 2 * (i % 3);
        if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
            count[i] += board[nx][ny];
        }
    }
}

void nextGeneration() {
    int newBoard[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int count = 0;
            countNeighbours(i, j, count);
            if (board[i][j] == 1 && (count < 2 || count > 3)) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && count == 3) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    while (1) {
        printBoard();
        nextGeneration();
        usleep(100000);
    }
    return 0;
}