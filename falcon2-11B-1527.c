//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int solveSudoku(int grid[9][9], int row, int col) {
    // Check if the current cell has a value
    if (grid[row][col]!= 0) {
        return 1;
    }

    // Check if the current cell has a candidate value
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (grid[i][j] == grid[row][col]) {
                return 1;
            }
        }
    }

    // Check if the current cell has a candidate value in the same row
    for (i = 0; i < 9; i++) {
        if (grid[row][i] == grid[row][col]) {
            return 1;
        }
    }

    // Check if the current cell has a candidate value in the same column
    for (i = 0; i < 9; i++) {
        if (grid[i][col] == grid[row][col]) {
            return 1;
        }
    }

    // Check if the current cell has a candidate value in the same 3x3 box
    int box_x = row - row % 3;
    int box_y = col - col % 3;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (grid[box_x + i][box_y + j] == grid[row][col]) {
                return 1;
            }
        }
    }

    // No candidate value found, so place a value
    for (i = 1; i <= 9; i++) {
        if (isValid(grid, row, col, i)) {
            grid[row][col] = i;
            if (solveSudoku(grid, row, col)) {
                return 1;
            }
            grid[row][col] = 0;
        }
    }

    // No solution found
    return 0;
}

int isValid(int grid[9][9], int row, int col, int value) {
    // Check if the current cell has a value
    if (grid[row][col]!= 0) {
        return 0;
    }

    // Check if the current cell has a candidate value
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (grid[i][j] == value) {
                return 0;
            }
        }
    }

    // Check if the current cell has a candidate value in the same row
    for (i = 0; i < 9; i++) {
        if (grid[i][col] == value) {
            return 0;
        }
    }

    // Check if the current cell has a candidate value in the same column
    for (i = 0; i < 9; i++) {
        if (grid[row][i] == value) {
            return 0;
        }
    }

    // Check if the current cell has a candidate value in the same 3x3 box
    int box_x = row - row % 3;
    int box_y = col - col % 3;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (grid[box_x + i][box_y + j] == value) {
                return 0;
            }
        }
    }

    // No candidate value found, so it is valid
    return 1;
}

int main() {
    int grid[9][9] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    if (solveSudoku(grid, 0, 0)) {
        printf("Sudoku solved!\n");
    } else {
        printf("No solution found\n");
    }

    return 0;
}