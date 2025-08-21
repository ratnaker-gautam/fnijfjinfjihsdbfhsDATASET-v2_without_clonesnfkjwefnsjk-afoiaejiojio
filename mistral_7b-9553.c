//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: light-weight
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

bool valid(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (grid[row][i] == num || grid[i][col] == num)
            return false;
    }

    int box_x = col / 3 * 3;
    int box_y = row / 3 * 3;

    for (int i = box_y; i < box_y + 3; i++) {
        for (int j = box_x; j < box_x + 3; j++) {
            if (grid[i][j] == num)
                return false;
        }
    }

    return true;
}

bool sudokuSolver(int grid[SIZE][SIZE], int row, int col) {
    if (row == SIZE)
        return true;

    if (col == SIZE) {
        sudokuSolver(grid, row + 1, 0);
        return true;
    }

    if (grid[row][col] != 0) {
        return sudokuSolver(grid, row, col + 1);
    }

    for (int num = 1; num <= SIZE; num++) {
        if (valid(grid, row, col, num)) {
            grid[row][col] = num;
            if (sudokuSolver(grid, row, col + 1))
                return true;
            grid[row][col] = 0;
        }
    }

    return false;
}

int main() {
    int grid[SIZE][SIZE] = {
        { 5, 3, 0, 0, 7, 0, 0, 0, 0 },
        { 6, 0, 0, 1, 9, 5, 0, 0, 0 },
        { 0, 9, 8, 0, 0, 0, 0, 6, 0 },
        { 8, 0, 0, 0, 6, 0, 0, 0, 3 },
        { 4, 0, 0, 8, 0, 3, 0, 0, 1 },
        { 7, 0, 2, 0, 0, 0, 0, 0, 6 },
        { 0, 6, 0, 0, 2, 8, 0, 0, 0 },
        { 0, 0, 4, 1, 0, 9, 5, 0, 0 },
        { 0, 0, 0, 8, 0, 0, 0, 7, 9 }
    };

    if (sudokuSolver(grid, 0, 0)) {
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}