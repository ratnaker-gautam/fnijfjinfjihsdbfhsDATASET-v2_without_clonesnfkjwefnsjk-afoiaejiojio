//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 20
#define COLS 30

void initBoard();
void printBoard(int board[ROWS][COLS]);
void nextGeneration(int board[ROWS][COLS]);

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];
    initBoard(board);
    int i, j;
    for (i = 0; i < 10; i++) {
        printBoard(board);
        nextGeneration(board);
        usleep(100000);
    }
    return 0;
}

void initBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0)
                printf("  ");
            else
                printf("* ");
        }
        printf("\n");
    }
}

void nextGeneration(int board[ROWS][COLS]) {
    int newBoard[ROWS][COLS];
    int i, j, k, count;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            count = 0;
            for (k = -1; k <= 1; k++) {
                if ((i + k >= 0) && (i + k < ROWS)) {
                    if ((j + k >= 0) && (j + k < COLS)) {
                        if (board[(i + k) / 2][(j + k) / 2] == 1)
                            count++;
                    }
                }
            }
            if (board[i][j] == 1 && (count < 2))
                newBoard[i][j] = 0;
            else if (board[i][j] == 0 && (count == 3))
                newBoard[i][j] = 1;
            else
                newBoard[i][j] = board[i][j];
        }
    }
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}