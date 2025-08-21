//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 40

int board[ROWS][COLS];

void initializeBoard() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void nextGeneration() {
    int i, j, count = 0;
    int newBoard[ROWS][COLS];

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            if (i > 0 && board[i - 1][j] == 1) {
                count++;
            }
            if (i < ROWS - 1 && board[i + 1][j] == 1) {
                count++;
            }
            if (j > 0 && board[i][j - 1] == 1) {
                count++;
            }
            if (j < COLS - 1 && board[i][j + 1] == 1) {
                count++;
            }

            if (board[i][j] == 1 && (count < 2 || count > 3)) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && count == 3) {
                newBoard[i][j] = 1;
            } else {
                newBoard[i][j] = board[i][j];
            }
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

int main() {
    int i;

    initializeBoard();
    printf("Generation 0:\n");
    printBoard();

    for (i = 0; i < 10; i++) {
        nextGeneration();
        printf("Generation %d:\n", i + 1);
        printBoard();
        sleep(1);
    }

    return 0;
}