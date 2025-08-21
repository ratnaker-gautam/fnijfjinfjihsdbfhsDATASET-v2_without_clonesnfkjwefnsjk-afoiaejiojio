//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 9

void printGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    // Check if 'num' is not in the given row
    for (int x = 0; x < SIZE; x++)
        if (grid[row][x] == num)
            return false;

    // Check if 'num' is not in the given column
    for (int x = 0; x < SIZE; x++)
        if (grid[x][col] == num)
            return false;

    // Check if 'num' is not in the 3x3 matrix
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[i + startRow][j + startCol] == num)
                return false;

    return true;
}

bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true; // Found an empty square
            }
        }
    }
    return false; // No empty square found
}

bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;

    // If there is no empty space, we're done
    if (!findEmptyLocation(grid, &row, &col))
        return true;

    // Try numbers 1 to 9
    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Assign num

            // Recursively attempt to solve the rest of the grid
            if (solveSudoku(grid))
                return true;
        }
        grid[row][col] = 0; // Undo assignment (backtracking)
    }
    return false; // Triggers backtracking
}

void copyGrid(int src[SIZE][SIZE], int dest[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            dest[r][c] = src[r][c];
        }
    }
}

int main() {
    int grid[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9},
    };

    printf("Original Sudoku Grid:\n");
    printGrid(grid);
    printf("\nSolving Sudoku...\n");

    if (solveSudoku(grid)) {
        printf("Solved Sudoku Grid:\n");
        printGrid(grid);
    } else {
        printf("No solution exists.");
    }

    return 0;
}