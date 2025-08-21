//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 9

bool isValid(int sudoku[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (sudoku[row][i] == num || sudoku[i][col] == num) {
            return false;
        }
    }

    int boxRow = row - row % 3, boxCol = col - col % 3;
    for (int i = boxRow; i < boxRow + 3; i++) {
        for (int j = boxCol; j < boxCol + 3; j++) {
            if (sudoku[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

bool solveSudoku(int sudoku[SIZE][SIZE], int row, int col) {
    if (row > SIZE || col > SIZE) {
        return true;
    }

    if (sudoku[row][col] != 0) {
        return solveSudoku(sudoku, row, col + 1);
    }

    for (int num = 1; num <= SIZE; num++) {
        if (isValid(sudoku, row, col, num)) {
            sudoku[row][col] = num;
            if (solveSudoku(sudoku, row, col + 1)) {
                return true;
            }
            sudoku[row][col] = 0;
        }
    }

    return false;
}

void printSudoku(int sudoku[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", sudoku[i][j]);
            if (j < SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("-----");
            for (int j = 0; j < SIZE; j++) {
                printf("--");
            }
            printf("--\n");
        }
    }
}

int main() {
    int sudoku[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    srand(time(NULL));

    if (solveSudoku(sudoku, 0, 0)) {
        printf("Solution:\n");
        printSudoku(sudoku);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}