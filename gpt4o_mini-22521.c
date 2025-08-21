//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdbool.h>

#define N 9

// A tale of two lovers: Love for Sudoku
bool isSafe(int grid[N][N], int row, int col, int num) {
    // See if the number we speak is already present in this row
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num) return false;
    }

    // See if the number is in this column
    for (int x = 0; x < N; x++) {
        if (grid[x][col] == num) return false;
    }

    // See if the number is in this 3x3 box
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) return false;
        }
    }
    // All is well; true love can thrive!
    return true;
}

bool solveSudoku(int grid[N][N]) {
    int row, col;
    bool empty = true;
    
    // Seek the next empty cell
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                empty = false; 
                break;
            }
        }
        if (!empty) break;
    }
    
    // If no empty cell found, perhaps it is destiny fulfilled
    if (empty) return true;

    // Engage in a passionate affair with numbers 1 through 9
    for (int num = 1; num <= 9; num++) {
        // Check if this number may walk the sacred halls
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;

            // Recursively pursue the path of happiness
            if (solveSudoku(grid)) return true;

            // Alas, we must part; the number must leave
            grid[row][col] = 0;
        }
    }
    // In the end, all hope may not be lost
    return false;
}

void printGrid(int grid[N][N]) {
    // Unfold the lovelorn grid for the world to see
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

int main() {
    // The woe and wonder of a Sudoku puzzle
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

    // A plea for resolution of sorrow
    if (solveSudoku(grid) == true) {
        printf("Hark! The completed Sudoku grid is as follows:\n");
        printGrid(grid);
    } else {
        printf("Oh cruel fate! No solution exists for this misery!\n");
    }
    
    return 0;
}