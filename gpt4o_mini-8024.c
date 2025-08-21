//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: introspective
#include <stdio.h>
#include <stdbool.h>

#define UNASSIGNED 0
#define N 9

// Function prototypes
bool solveSudoku(int grid[N][N]);
bool isSafe(int grid[N][N], int row, int col, int num);
void printGrid(int grid[N][N]);

// Main function
int main() {
    // A sample Sudoku puzzle (0s represent unassigned cells)
    int grid[N][N] = {
        {5, 3, UNASSIGNED, UNASSIGNED, 7, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED},
        {6, UNASSIGNED, UNASSIGNED, 1, 9, 5, UNASSIGNED, UNASSIGNED, UNASSIGNED},
        {UNASSIGNED, 9, 8, UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6, UNASSIGNED},
        {8, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6, UNASSIGNED, UNASSIGNED, UNASSIGNED, 3},
        {4, UNASSIGNED, UNASSIGNED, 8, UNASSIGNED, 3, UNASSIGNED, UNASSIGNED, 1},
        {7, UNASSIGNED, UNASSIGNED, UNASSIGNED, 2, UNASSIGNED, UNASSIGNED, UNASSIGNED, 6},
        {UNASSIGNED, 6, UNASSIGNED, UNASSIGNED, UNASSIGNED, 2, 8, UNASSIGNED, UNASSIGNED},
        {UNASSIGNED, UNASSIGNED, UNASSIGNED, 4, 1, 9, UNASSIGNED, UNASSIGNED, 5},
        {UNASSIGNED, UNASSIGNED, UNASSIGNED, UNASSIGNED, 8, UNASSIGNED, UNASSIGNED, 7, 9}
    };

    // Initiating the solving process
    if (solveSudoku(grid)) {
        printGrid(grid);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}

// Function to solve the Sudoku using backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col;

    // Check for an unassigned cell
    bool isFull = true;
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == UNASSIGNED) {
                isFull = false; // Found an empty cell
                break;
            }
        }
        if (!isFull) break; // Break outer loop if empty cell was found
    }

    // If no unassigned cell is found, the puzzle is solved
    if (isFull) {
        return true;
    }

    // Try different digits from 1 to 9 for the unassigned location
    for (int num = 1; num <= 9; num++) {
        // Check if it's safe to assign num to the cell
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Assign num

            // Recursively attempt to solve with this assignment
            if (solveSudoku(grid)) {
                return true;
            }
            // If it didn't lead to a solution, reset the cell
            grid[row][col] = UNASSIGNED;
        }
    }
    // Trigger backtracking
    return false;
}

// Function to check if a number can be placed in a given cell
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check if the num is not in the given row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) return false;
    }

    // Check if the num is not in the given column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num) return false;
    }

    // Check the 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) return false;
        }
    }

    return true; // Valid placement
}

// Utility function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}