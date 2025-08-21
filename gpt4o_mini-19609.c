//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: automated
#include <stdio.h>
#include <stdbool.h>

#define N 9

// Function to print the Sudoku board
void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in the given row
bool isRowSafe(int grid[N][N], int row, int num) {
    for (int col = 0; col < N; col++) {
        if (grid[row][col] == num)
            return false;
    }
    return true;
}

// Function to check if a number is valid in the given column
bool isColSafe(int grid[N][N], int col, int num) {
    for (int row = 0; row < N; row++) {
        if (grid[row][col] == num)
            return false;
    }
    return true;
}

// Function to check if a number is valid in the 3x3 box
bool isBoxSafe(int grid[N][N], int startRow, int startCol, int num) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (grid[row + startRow][col + startCol] == num)
                return false;
        }
    }
    return true;
}

// Function to check if it's safe to place the number
bool isSafe(int grid[N][N], int row, int col, int num) {
    return isRowSafe(grid, row, num) && 
           isColSafe(grid, col, num) && 
           isBoxSafe(grid, row - row % 3, col - col % 3, num);
}

// Function to solve the Sudoku puzzle using backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col;
    bool isEmpty = true;

    // Find an empty cell in the grid
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) { // 0 indicates an empty cell
                isEmpty = false;
                break;
            }
        }
        if (!isEmpty) 
            break;
    }

    // If no empty cell is found, the puzzle is solved
    if (isEmpty)
        return true;

    // Try digits from 1 to 9 in the empty cell
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Assign num to cell

            // Recur to see if the solution works
            if (solveSudoku(grid))
                return true;

            // If it doesn't work out, reset and try next number
            grid[row][col] = 0;
        }
    }
    return false;
}

// Helper function to fill the grid with sample values
void fillSampleGrid(int grid[N][N]) {
    int sampleGrid[N][N] = {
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
    for (int r = 0; r < N; r++)
        for (int d = 0; d < N; d++)
            grid[r][d] = sampleGrid[r][d];
}

int main() {
    int grid[N][N];
    fillSampleGrid(grid);
    
    printf("Initial Sudoku Grid:\n");
    printGrid(grid);
    
    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku Grid:\n");
        printGrid(grid);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}