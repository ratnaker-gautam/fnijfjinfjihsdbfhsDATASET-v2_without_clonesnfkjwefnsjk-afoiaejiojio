//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 5
#define BLANK 0

typedef struct {
    int value;
    int row;
    int col;
} cell;

bool isValid(int sudoku[SIZE][SIZE], int num, int row, int col, int box) {
    for (int i = 0; i < SIZE; i++) {
        if (sudoku[row][i] == num || sudoku[i][col] == num) {
            return false;
        }
    }

    int boxStartRow = (row - row % SIZE) / SIZE * SIZE;
    int boxStartCol = (col - col % SIZE) / SIZE * SIZE;

    for (int i = boxStartRow; i < boxStartRow + SIZE; i++) {
        for (int j = boxStartCol; j < boxStartCol + SIZE; j++) {
            if (sudoku[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

bool solveSudoku(int sudoku[SIZE][SIZE], int row, int col) {
    if (row >= SIZE) {
        return true;
    }

    if (col >= SIZE) {
        return solveSudoku(sudoku, row + 1, 0);
    }

    if (sudoku[row][col] != BLANK) {
        return solveSudoku(sudoku, row, col + 1);
    }

    for (int num = 1; num <= SIZE; num++) {
        if (isValid(sudoku, num, row, col, (row - row % SIZE) / SIZE * SIZE + col / SIZE)) {
            sudoku[row][col] = num;
            if (solveSudoku(sudoku, row, col + 1)) {
                return true;
            }
            sudoku[row][col] = BLANK;
        }
    }

    return false;
}

void printSudoku(int sudoku[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int sudoku[SIZE][SIZE] = {
        {3, 0, 6, 5, 0},
        {5, 2, 0, 0, 0},
        {0, 8, 7, 0, 9},
        {9, 0, 0, 8, 0},
        {0, 0, 3, 0, 0}
    };

    solveSudoku(sudoku, 0, 0);
    printSudoku(sudoku);

    return 0;
}