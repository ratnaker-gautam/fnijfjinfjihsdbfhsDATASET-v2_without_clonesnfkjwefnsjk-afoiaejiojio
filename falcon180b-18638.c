//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void initBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration(int board[ROWS][COLS]) {
    int newBoard[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int aliveNeighbors = 0;

            if (i > 0 && board[i-1][j]) aliveNeighbors++;
            if (i < ROWS-1 && board[i+1][j]) aliveNeighbors++;
            if (j > 0 && board[i][j-1]) aliveNeighbors++;
            if (j < COLS-1 && board[i][j+1]) aliveNeighbors++;

            if (board[i][j]) {
                if (aliveNeighbors < 2) {
                    newBoard[i][j] = 0;
                } else if (aliveNeighbors > 3) {
                    newBoard[i][j] = 0;
                } else {
                    newBoard[i][j] = 1;
                }
            } else {
                if (aliveNeighbors == 3) {
                    newBoard[i][j] = 1;
                } else {
                    newBoard[i][j] = 0;
                }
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
    int board[ROWS][COLS];
    initBoard(board);

    while (1) {
        system("clear");
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }

    return 0;
}