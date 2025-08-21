//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: mathematical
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

// Function to check if a number can be placed in the given row
bool canPlaceInRow(int grid[N][N], int row, int num) {
    for (int col = 0; col < N; col++) {
        if (grid[row][col] == num) {
            return false;
        }
    }
    return true;
}

// Function to check if a number can be placed in the given column
bool canPlaceInCol(int grid[N][N], int col, int num) {
    for (int row = 0; row < N; row++) {
        if (grid[row][col] == num) {
            return false;
        }
    }
    return true;
}

// Function to check if a number can be placed in the 3x3 box
bool canPlaceInBox(int grid[N][N], int startRow, int startCol, int num) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (grid[row + startRow][col + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

// Function to check if a number can be placed at grid[row][col]
bool canPlace(int grid[N][N], int row, int col, int num) {
    return canPlaceInRow(grid, row, num) && 
           canPlaceInCol(grid, col, num) && 
           canPlaceInBox(grid, row - row % 3, col - col % 3, num);
}

// Recursive function to solve the Sudoku puzzle
bool solveSudoku(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (grid[row][col] == 0) { // Empty cell found
                for (int num = 1; num <= N; num++) {
                    if (canPlace(grid, row, col, num)) {
                        grid[row][col] = num; // Place the number
                        if (solveSudoku(grid)) {
                            return true; // If success, return
                        }
                        grid[row][col] = 0; // Backtrack
                    }
                }
                return false; // Return if no number can be placed
            }
        }
    }
    return true; // Solved
}

// Function to initialize the Sudoku grid
void initializeGrid(int grid[N][N]) {
    // You can put your own Sudoku puzzle here, 0 represents an empty cell
    int sample[N][N] = {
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
    
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            grid[r][d] = sample[r][d];
        }
    }
}

// Main function
int main() {
    int grid[N][N];
    initializeGrid(grid);
    
    printf("Sudoku Puzzle:\n");
    printGrid(grid);
    
    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists for the given Sudoku.\n");
    }
    
    return 0;
}