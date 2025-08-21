//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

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
            printf("%d", board[i][j]);
        }
        printf("\n");
    }
}

void nextGeneration() {
    int newBoard[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int aliveNeighbours = 0;

            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k == 0 && l == 0) || (k == -1 && l == -1) || (k == 1 && l == 1))
                        continue;

                    int x = i + k;
                    int y = j + l;

                    if (x >= 0 && x < ROWS && y >= 0 && y < COLS) {
                        if (board[x][y] == 1) {
                            aliveNeighbours++;
                        }
                    }
                }
            }

            if (board[i][j] == 1 && (aliveNeighbours < 2 || aliveNeighbours > 3)) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && aliveNeighbours == 3) {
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
        printf("\n");
        usleep(100000);
    }

    return 0;
}