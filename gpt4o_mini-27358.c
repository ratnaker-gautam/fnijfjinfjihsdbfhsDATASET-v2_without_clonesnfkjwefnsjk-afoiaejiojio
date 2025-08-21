//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: grateful
#include <stdio.h>
#include <stdbool.h>

#define N 9

// Function to print the Sudoku board
void printGrid(int grid[N][N]) {
    printf("Here is the current Sudoku grid:\n");
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

// Function to check if a number can be placed in the given position
bool isSafe(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        // Check if num is in the row
        if (grid[row][x] == num) {
            return false;
        }
        // Check if num is in the column
        if (grid[x][col] == num) {
            return false;
        }
        // Check if num is in the 3x3 box
        if (grid[3 * (row / 3) + x / 3][3 * (col / 3) + x % 3] == num) {
            return false;
        }
    }
    return true;
}

// Function to solve the Sudoku using backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col;
    bool emptyCell = false;

    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) { // Check for empty cell
                emptyCell = true;
                break;
            }
        }
        if (emptyCell) {
            break;
        }
    }

    // If there is no empty cell, we are done
    if (!emptyCell) {
        return true;
    }

    // Try numbers from 1 to 9
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Assigning num to the cell

            // Recursively call solveSudoku
            if (solveSudoku(grid)) {
                return true;
            }

            // If assigning num doesn't lead to a solution, reset the cell
            grid[row][col] = 0;
        }
    }
    return false; // Triggers backtrack
}

// Function to fill the grid with an initial valid Sudoku puzzle
void fillGrid(int grid[N][N]) {
    const int initialGrid[N][N] = {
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

    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            grid[row][col] = initialGrid[row][col];
        }
    }
}

// Main function to drive the program
int main() {
    int grid[N][N];
    fillGrid(grid);
    
    printf("Initial Sudoku grid:\n");
    printGrid(grid);

    if (solveSudoku(grid)) {
        printf("Sudoku grid solved successfully!\n");
        printGrid(grid);
    } else {
        printf("No solution exists for the given Sudoku grid.\n");
    }

    return 0;
}