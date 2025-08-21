//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define N 9

void printGrid(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

int isSafe(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) {
            return 0; // Check row
        }
        if (grid[x][col] == num) {
            return 0; // Check column
        }
        if (grid[3 * (row / 3) + x / 3][3 * (col / 3) + x % 3] == num) {
            return 0; // Check 3x3 grid
        }
    }
    return 1;
}

int solveSudoku(int grid[N][N]) {
    int row, col;
    int isEmpty = 1;

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                isEmpty = 0; // We've found an empty cell
                break;
            }
        }
        if (!isEmpty) break; // Break outer loop if empty cell is found
    }

    if (isEmpty) return 1; // Puzzle solved

    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Assign num

            if (solveSudoku(grid)) { // Recursively attempt to solve
                return 1;
            }
            grid[row][col] = 0; // Undo assignment (backtracking)
        }
    }
    return 0; // Trigger backtracking
}

int main() {
    // 0 means empty cells
    int grid[N][N] = {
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

    printf("Given Sudoku grid is:\n");
    printGrid(grid);

    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku grid is:\n");
        printGrid(grid);
    } else {
        printf("No solution exists\n");
    }

    return 0;
}