//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 9
#define COLS 9

int board[ROWS][COLS];

void initBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int isValid(int row, int col, int num) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    for (j = 0; j < COLS; j++) {
        if (board[row][j] == num) {
            return 0;
        }
    }
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (i = boxRow; i < boxRow + 3; i++) {
        for (j = boxCol; j < boxCol + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int checkBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

void solveSudoku() {
    srand(time(NULL));
    int row, col;
    while (!checkBoard()) {
        row = rand() % ROWS;
        col = rand() % COLS;
        if (board[row][col] == 0) {
            int num = rand() % 9 + 1;
            if (isValid(row, col, num)) {
                board[row][col] = num;
            }
        }
    }
}

int main() {
    initBoard();
    solveSudoku();
    printBoard();
    return 0;
}