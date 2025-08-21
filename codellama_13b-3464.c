//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: interoperable
/* Sudoku Solver in C */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>

#define N 9

// Function to check if a number is in a row, column, or block
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check if the number is in the same row
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num) return false;
    }

    // Check if the number is in the same column
    for (int i = 0; i < N; i++) {
        if (grid[i][col] == num) return false;
    }

    // Check if the number is in the same block
    int rowStart = (row / 3) * 3;
    int colStart = (col / 3) * 3;
    for (int i = rowStart; i < rowStart + 3; i++) {
        for (int j = colStart; j < colStart + 3; j++) {
            if (grid[i][j] == num) return false;
        }
    }

    return true;
}

// Function to solve the Sudoku puzzle
bool solveSudoku(int grid[N][N]) {
    // Find an empty cell
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                // Fill the cell with a number
                for (int num = 1; num <= N; num++) {
                    if (isSafe(grid, row, col, num)) {
                        grid[row][col] = num;

                        // Check if the puzzle is solved
                        if (solveSudoku(grid)) return true;

                        // Backtrack and try a different number
                        grid[row][col] = 0;
                    }
                }

                // If no number can be placed in the cell, return false
                return false;
            }
        }
    }

    // If all cells are filled, return true
    return true;
}

// Main function
int main() {
    // Initialize the grid
    int grid[N][N] = {
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0, 0, 0 }
    };

    // Solve the Sudoku puzzle
    if (solveSudoku(grid)) {
        // Print the solved grid
        for (int row = 0; row < N; row++) {
            for (int col = 0; col < N; col++) {
                printf("%d ", grid[row][col]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}