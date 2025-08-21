//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: future-proof
#include <stdio.h>
#include <stdbool.h>

#define N 9 // Size of the Sudoku grid

// Function Declarations
void printGrid(int grid[N][N]);
bool isSafe(int grid[N][N], int row, int col, int num);
bool solveSudoku(int grid[N][N]);
bool findEmptyLocation(int grid[N][N], int *row, int *col);
bool isValid(int grid[N][N], int row, int col, int num);

/**
 * Print the Sudoku grid
 */
void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

/**
 * Check if it's safe to place the number in the specified cell
 */
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check Row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) return false;
    }

    // Check Column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num) return false;
    }

    // Check 3x3 Box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) return false;
        }
    }
    return true;
}

/**
 * Solve the Sudoku using backtracking
 */
bool solveSudoku(int grid[N][N]) {
    int row, col;

    // If there is no empty space left, we are done
    if (!findEmptyLocation(grid, &row, &col))
        return true;

    // Try numbers from 1 to 9
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            // Assigning the number to the cell
            grid[row][col] = num;

            // Recursively attempt to fill in the rest of the grid
            if (solveSudoku(grid)) return true;

            // If the number doesn't lead to a solution, reset the cell
            grid[row][col] = 0;
        }
    }
    return false; // Trigger backtracking
}

/**
 * Find an empty location in the grid
 */
bool findEmptyLocation(int grid[N][N], int *row, int *col) {
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            if (grid[r][c] == 0) {
                *row = r;
                *col = c;
                return true; // Found an empty location
            }
        }
    }
    return false; // No empty location found
}

/**
 * The main function to execute the Sudoku solver
 */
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

    if (solveSudoku(grid)) {
        printGrid(grid);
    } else {
        printf("No solution exists\n");
    }

    return 0;
}