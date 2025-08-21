//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

void generateSudoku(int sudoku[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            sudoku[i][j] = rand() % 9 + 1;
        }
    }
}

int isValid(int sudoku[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (sudoku[row][i] == num || sudoku[i][col] == num) {
            return 0;
        }
    }
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (i = boxRow; i < boxRow + 3; i++) {
        for (j = boxCol; j < boxCol + 3; j++) {
            if (sudoku[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int backtrack(int sudoku[SIZE][SIZE], int row, int col) {
    if (row == SIZE) {
        return 1;
    }
    if (col == SIZE) {
        return backtrack(sudoku, row + 1, 0);
    }
    if (sudoku[row][col]!= 0) {
        return backtrack(sudoku, row, col + 1);
    }
    for (int num = 1; num <= 9; num++) {
        if (isValid(sudoku, row, col, num)) {
            sudoku[row][col] = num;
            if (backtrack(sudoku, row, col + 1)) {
                return 1;
            }
        }
    }
    sudoku[row][col] = 0;
    return 0;
}

int main() {
    srand(time(NULL));
    int sudoku[SIZE][SIZE];
    generateSudoku(sudoku);
    printf("Before:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
    backtrack(sudoku, 0, 0);
    printf("\nAfter:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
    return 0;
}