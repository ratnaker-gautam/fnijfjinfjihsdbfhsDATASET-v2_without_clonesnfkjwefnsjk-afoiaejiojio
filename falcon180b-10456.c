//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 100
#define COLS 100
#define POPULATION 200

int board[ROWS][COLS];
int nextBoard[ROWS][COLS];

void initializeBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void countNeighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i == 0 && j == 0) || (i!= 0 && j!= 0)) {
                int row = x + i;
                int col = y + j;
                if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
                    count += board[row][col];
                }
            }
        }
    }
    nextBoard[x][y] = (count == 2 || count == 3)? 1 : 0;
}

void updateBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int count = 0;
            countNeighbors(i, j);
            nextBoard[i][j] = (board[i][j] == 1 && count == 2 || board[i][j] == 0 && count == 3)? 1 : 0;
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
    initializeBoard();
    printBoard();
    for (int i = 0; i < POPULATION; i++) {
        updateBoard();
        printBoard();
        usleep(100000);
    }
    return 0;
}