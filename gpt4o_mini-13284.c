//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: relaxed
#include <stdio.h>
#include <stdbool.h>

#define UNASSIGNED 0
#define N 9

// Function to print the Sudoku array
void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%2d ", grid[r][d]);
        }
        printf("\n");
    }
}

// Check if a number can be placed in the given position
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check if the number is not in the current row and column
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }

    // Check the 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int r = 0; r < 3; r++) {
        for (int d = 0; d < 3; d++) {
            if (grid[r + startRow][d + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

// Utility function to solve the Sudoku using backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col;
    bool empty = true;

    // Check for an empty space in the grid
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == UNASSIGNED) {
                empty = false;
                break;
            }
        }
        if (!empty) {
            break;
        }
    }

    // If there's no empty space left, we are done
    if (empty) {
        return true;
    }

    // Try numbers 1-9 in the empty space
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            // Recur to see if this leads to a solution
            if (solveSudoku(grid)) {
                return true;
            }
            // If it doesn't lead to a solution, reset the cell
            grid[row][col] = UNASSIGNED;
        }
    }
    return false; // Trigger backtracking
}

// Main function to test the solver
int main() {
    int grid[N][N] = {
        {5, 3, UNASSIGNED, UNASSIGNED, 7, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED},
        {6, UNASSIGNED, UNASSIGNED, 1, 9, 5, UNASSIGNED, UNASSIGNED, UNASSIGNED},
        {UNASSIGNED, 9, 8, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6, UNASSIGNED},
        {8, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6, UNASSIGNED, UNASSIGNED, UNASSIGNED, 3},
        {4, UNASSIGNED, UNASSIGNED, 8, UNASSIGNED, 3, UNASSIGNED, UNASSIGNED, 1},
        {7, UNASSIGNED, UNASSIGNED, UNASSIGNED, 2, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6},
        {UNASSIGNED, 6, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 2, 8, UNASSIGNED},
        {UNASSIGNED, UNASSIGNED, UNASSIGNED, 4, 1, 9, UNASSIGNED, UNASSIGNED, 5},
        {UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 8, UNASSIGNED, UNASSIGNED, 7, 9}
    };

    printf("Sudoku grid to solve:\n");
    printGrid(grid);

    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku grid:\n");
        printGrid(grid);
    } else {
        printf("No solution exists!\n");
    }

    return 0;
}