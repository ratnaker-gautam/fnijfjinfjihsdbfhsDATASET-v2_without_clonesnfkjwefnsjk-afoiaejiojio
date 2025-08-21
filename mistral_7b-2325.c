//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define SIZE 9
#define SQSIZE (SIZE * SIZE)
bool isValid(int grid[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (grid[row][i] == num || grid[i][col] == num) {
            return false;
        }
    }
    for (i = 0; i < row; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == num) {
                return false;
            }
        }
    }
    for (i = row; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == num) {
                return false;
            }
        }
    }
    return true;
}
void printSudoku(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
            if (j == SIZE - 1) {
                printf("\n");
            }
        }
    }
}
bool solveSudoku(int grid[SIZE][SIZE], int row, int col) {
    int num, i, j;
    if (row == SIZE && col == SIZE) {
        return true;
    }
    if (grid[row][col] != 0) {
        return solveSudoku(grid, row, col + 1);
    }
    for (num = 1; num <= SIZE; num++) {
        if (isValid(grid, row, col, num)) {
            grid[row][col] = num;
            if (solveSudoku(grid, row, col + 1)) {
                return true;
            }
            grid[row][col] = 0;
        }
    }
    return false;
}
int main() {
    int grid[SIZE][SIZE] = {
        { 3, 0, 6, 5, 0, 8, 4, 0, 0 },
        { 5, 2, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 8, 7, 0, 0, 0, 0, 3, 1 },
        { 0, 0, 3, 0, 1, 0, 0, 8, 0 },
        { 9, 0, 0, 8, 6, 3, 0, 0, 5 },
        { 0, 5, 0, 0, 9, 0, 6, 0, 0 },
        { 1, 3, 0, 0, 0, 0, 2, 5, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 7, 4 },
        { 0, 0, 5, 2, 0, 6, 3, 0, 0 }
    };
    srand(time(NULL));
    if (solveSudoku(grid, 0, 0)) {
        printSudoku(grid);
    } else {
        printf("Error: Unable to solve the puzzle.\n");
    }
    return 0;
}