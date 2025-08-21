//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define N 9 // Size of the Sudoku grid

// Function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    printf("Current Sudoku Grid:\n");
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check whether placing `num` in `grid[row][col]` is valid
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check row and column
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }

    // Check 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

// Function to find an empty space in the grid
bool findEmptyLocation(int grid[N][N], int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true; // Empty space found
            }
        }
    }
    return false; // No empty space
}

// Recursive function to solve the Sudoku using backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col;

    // If there is no empty space left, return true (solved)
    if (!findEmptyLocation(grid, &row, &col)) {
        return true;
    }

    // Try numbers from 1 to 9
    for (int num = 1; num <= 9; num++) {
        // Check if it's safe to place `num` in `grid[row][col]`
        if (isSafe(grid, row, col, num)) {
            // Place `num` in the empty space
            grid[row][col] = num;

            // Recursively attempt to solve the rest of the grid
            if (solveSudoku(grid)) {
                return true;
            }

            // If it fails, reset the grid position (backtrack)
            grid[row][col] = 0;
        }
    }

    return false; // Trigger backtrack
}

// Wrapper function to initiate the Sudoku solving process
void solvePuzzle(int grid[N][N]) {
    printf("Attempting to solve the Sudoku puzzle...\n\n");
    if (solveSudoku(grid) == true) {
        printf("Sudoku solved successfully!\n");
        printGrid(grid);
    } else {
        printf("No solution exists for the given Sudoku puzzle.\n");
    }
}

int main() {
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

    printGrid(grid);
    solvePuzzle(grid);

    return 0;
}