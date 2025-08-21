//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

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
            int aliveNeighbours = 0;

            if (i > 0 && board[i - 1][j]) {
                aliveNeighbours++;
            }
            if (i < ROWS - 1 && board[i + 1][j]) {
                aliveNeighbours++;
            }
            if (j > 0 && board[i][j - 1]) {
                aliveNeighbours++;
            }
            if (j < COLS - 1 && board[i][j + 1]) {
                aliveNeighbours++;
            }

            if (aliveNeighbours == 3 || aliveNeighbours == 2 && board[i][j]) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = 0;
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

    int iterations = 0;

    while (1) {
        printBoard(board);
        iterations++;

        if (iterations == 10) {
            break;
        }

        nextGeneration(board);
    }

    return 0;
}