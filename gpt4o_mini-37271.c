//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: configurable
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

// Check if a number can be placed in a given row
bool canPlaceInRow(int grid[N][N], int row, int num) {
    for (int col = 0; col < N; col++)
        if (grid[row][col] == num)
            return false;
    return true;
}

// Check if a number can be placed in a given column
bool canPlaceInCol(int grid[N][N], int col, int num) {
    for (int row = 0; row < N; row++)
        if (grid[row][col] == num)
            return false;
    return true;
}

// Check if a number can be placed in a 3x3 box
bool canPlaceInBox(int grid[N][N], int startRow, int startCol, int num) {
    for (int row = 0; row < 3; row++)
        for (int col = 0; col < 3; col++)
            if (grid[row + startRow][col + startCol] == num)
                return false;
    return true;
}

// Check if it's safe to place a number in a specific cell
bool isSafe(int grid[N][N], int row, int col, int num) {
    return canPlaceInRow(grid, row, num) &&
           canPlaceInCol(grid, col, num) &&
           canPlaceInBox(grid, row - row % 3, col - col % 3, num);
}

// Recursive function to solve the Sudoku
bool solveSudoku(int grid[N][N]) {
    int row, col;
    bool emptyFound = false;

    // Find the next empty cell
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                emptyFound = true;
                break;
            }
        }
        if (emptyFound)
            break;
    }

    // If there is no empty cell, we are done
    if (!emptyFound)
        return true;

    // Try placing numbers 1 to 9 in the empty cell
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Place the number

            // Recur to see if this leads to a solution
            if (solveSudoku(grid))
                return true;

            // If this doesn't solve the Sudoku, backtrack
            grid[row][col] = 0; // Reset the cell
        }
    }

    return false; // Trigger backtracking
}

// Main function to run the Sudoku solver
int main() {
    int sudokuGrid[N][N] = {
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

    printf("Sudoku Puzzle:\n");
    printGrid(sudokuGrid);

    if (solveSudoku(sudokuGrid)) {
        printf("\nSolved Sudoku:\n");
        printGrid(sudokuGrid);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}