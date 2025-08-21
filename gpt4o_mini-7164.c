//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: shape shifting
#include <stdio.h>
#include <stdbool.h>

#define N 9

// Function to print the grid
void printGrid(int grid[N][N]) {
    printf(" -----------------------\n");
    for (int r = 0; r < N; r++) {
        printf("| ");
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
            if ((d + 1) % 3 == 0) printf("| ");
        }
        printf("\n");
        if ((r + 1) % 3 == 0) printf(" -----------------------\n");
    }
}

// Check if assigned number in the grid is valid or not
bool isSafe(int grid[N][N], int row, int col, int num) {
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }

    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;
            }
        }
    }
    return true;
}

// Main function to solve the Sudoku puzzle using backtracking
bool solveSudoku(int grid[N][N]) {
    int row, col, isEmpty = 1;
    
    // Check for empty cells
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                isEmpty = 0;
                break;
            }
        }
        if (!isEmpty) break;
    }
    
    // If no empty space left, puzzle is solved
    if (isEmpty) return true;

    // Try numbers 1 to 9
    for (int num = 1; num <= N; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Assign number
            
            if (solveSudoku(grid)) return true; // Recursively try next
            
            grid[row][col] = 0; // Reset (backtrack)
        }
    }
    return false;
}

// Function to initiate the solving process
void startSudokuSolver(int grid[N][N]) {
    printf("Initial Sudoku puzzle:\n");
    printGrid(grid);
    
    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku puzzle:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists.");
    }
}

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
    
    startSudokuSolver(grid);
    return 0;
}