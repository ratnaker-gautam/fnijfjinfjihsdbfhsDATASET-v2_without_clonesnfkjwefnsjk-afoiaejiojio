//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: mathematical
#include <stdio.h>
#include <stdbool.h>

#define N 9

// Utility function to print the Sudoku grid
void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

// Check if it is safe to place a number in the specified row, column and box
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check if the number is not repeated in the current row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num)
            return false;
    }

    // Check if the number is not repeated in the current column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num)
            return false;
    }

    // Calculate the starting point of the 3x3 box
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    // Check if the number is not repeated in the 3x3 box
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num)
                return false;
        }
    }
    return true;
}

// Recursive function to solve the Sudoku puzzle
bool solveSudoku(int grid[N][N]) {
    int row, col;

    // Search for an empty cell to fill
    bool emptyFound = false;
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) { // 0 indicates an empty cell
                emptyFound = true;
                break;
            }
        }
        if (emptyFound)
            break;
    }

    // If there is no empty cell, Sudoku is solved
    if (!emptyFound)
        return true;

    // Attempt to place digits 1 to 9 in the empty cell
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Place the number

            if (solveSudoku(grid)) // Recur to see if it leads to a solution
                return true;
        }
        grid[row][col] = 0; // Undo & try another number
    }
    return false; // Trigger backtracking
}

// Function to initialize the Sudoku grid
void initializeGrid(int grid[N][N]) {
    int tempGrid[N][N] = {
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
    
    // Copy temporary grid data into the main grid
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            grid[r][c] = tempGrid[r][c];
}

int main() {
    int grid[N][N];
    initializeGrid(grid);
    
    printf("Original Sudoku Grid:\n");
    printGrid(grid);
    
    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku Grid:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists for the given Sudoku.\n");
    }
    
    return 0;
}