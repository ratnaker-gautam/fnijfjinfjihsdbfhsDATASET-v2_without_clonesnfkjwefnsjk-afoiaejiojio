//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: lively
#include <stdio.h>
#include <stdbool.h>

#define N 9 // Define the size of the Sudoku grid

// Function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    printf("Sudoku Grid:\n");
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
    printf("\n");
}

// Function to check if it's safe to place a number in the position
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check the row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) {
            return false;
        }
    }

    // Check the column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num) {
            return false;
        }
    }

    // Check the 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }

    return true; // All checks passed, safe to place!
}

// Solve the Sudoku using backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col;
    bool isEmpty = true;

    // Find an empty space in the grid
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                isEmpty = false;
                break; // Break out of inner loop
            }
        }
        if (!isEmpty) {
            break; // Break out of outer loop also
        }
    }

    if (isEmpty) {
        return true; // The grid is completely filled!
    }

    // Try each number from 1 to 9
    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Place the number

            // Recursively attempt to fill the rest of the grid
            if (solveSudoku(grid)) {
                return true; // Solution found!
            }

            grid[row][col] = 0; // Backtrack if not successful
        }
    }

    return false; // Trigger backtracking
}

// Main function to test the Sudoku solver
int main() {
    // Example Sudoku puzzle (0 represents empty cells)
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

    printf("Original ");
    printGrid(grid);

    // Start solving Sudoku
    if (solveSudoku(grid)) {
        printf("Solved ");
        printGrid(grid); // Print the solved grid
    } else {
        printf("No solution exists!\n");
    }

    return 0;
}