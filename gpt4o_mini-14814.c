//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: mathematical
#include <stdio.h>
#include <stdbool.h>

#define N 9 // Size of the Sudoku grid

// Function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

// Function to check if a number can be placed in a given row, column and box
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check if the number is not in the same row and column
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }

    // Check if the number is not in the same 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    
    return true; // The number can be placed safely
}

// Function to solve the Sudoku using backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col, isEmpty = 1;

    // Check for an empty cell
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                isEmpty = 0; // Found an empty cell
                break;
            }
        }
        if (isEmpty == 0) {
            break; // Break out of row loop
        }
    }

    // If no empty cell, the Sudoku is solved
    if (isEmpty == 1) {
        return true;
    }

    // Try numbers from 1 to 9 at the empty cell
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Assign number to the cell

            // Recursively attempt to solve the rest of the Sudoku
            if (solveSudoku(grid)) {
                return true; // Sudoku solved
            }

            // If placing num doesn't lead to a solution, reset the cell
            grid[row][col] = 0;
        }
    }

    return false; // Trigger backtracking
}

// Driver function to test the solver
int main() {
    // Sample Sudoku puzzle (0 represents empty cells)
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

    if (solveSudoku(grid)) {
        printGrid(grid); // Print solved Sudoku
    } else {
        printf("No solution exists\n");
    }

    return 0; // Indicate successful execution
}