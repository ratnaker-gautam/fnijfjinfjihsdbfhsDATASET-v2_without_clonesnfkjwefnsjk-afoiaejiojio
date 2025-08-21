//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: mind-bending
#include <stdio.h>
#include <stdbool.h>

#define N 9

// Function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

// Check if a number can be placed at a specific position
bool isSafe(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num ||
            grid[row - row % 3 + x / 3][col - col % 3 + x % 3] == num) {
            return false;
        }
    }
    return true;
}

// Recursive backtracking function to solve the Sudoku
bool solveSudoku(int grid[N][N]) {
    int row, col;
    bool empty = true;

    // Find an empty space in the grid (represented by 0)
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                empty = false;
                break;
            }
        }
        if (!empty) break;
    }

    // If there is no empty space, we are done!
    if (empty) return true;

    // Try numbers from 1 to 9
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;  // Place the number

            // Recursively attempt to solve the grid
            if (solveSudoku(grid)) return true;

            // If unsuccessful, backtrack
            grid[row][col] = 0;  // Reset the cell
        }
    }
    return false;  // Trigger backtracking
}

// Main function to drive the program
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

    printf("Sudoku Grid Before Solving:\n");
    printGrid(grid);

    // Invoke solver
    if (solveSudoku(grid)) {
        printf("\nSudoku Grid After Solving:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists!\n");
    }
    return 0;
}