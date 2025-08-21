//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: romantic
#include <stdio.h>
#include <stdbool.h>

// The dance of 9, a lover's embrace
#define UNASSIGNED 0
#define N 9

// Prototypes of our heartfelt functions
bool isSafe(int grid[N][N], int row, int col, int num);
bool solveSudoku(int grid[N][N]);
void printGrid(int grid[N][N]);

// The lovingly crafted Sudoku grid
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

// A gentle confirmation echoing in the realms of logic
bool isSafe(int grid[N][N], int row, int col, int num) {
    // Check the row and column
    for (int x = 0; x < N; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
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
    return true;
}

// A romantic pursuit of finding the uncharted
bool solveSudoku(int grid[N][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (grid[row][col] == UNASSIGNED) {
                // The lover's exploration of numbers
                for (int num = 1; num <= N; num++) {
                    if (isSafe(grid, row, col, num)) {
                        grid[row][col] = num; // Assign the number
                        // Seek the path of truth
                        if (solveSudoku(grid))
                            return true;
                        grid[row][col] = UNASSIGNED; // Backtrack, oh sweet regret
                    }
                }
                return false; // No number fit for love
            }
        }
    }
    return true; // The puzzle is complete!
}

// The art of unveiling the solution
void printGrid(int grid[N][N]) {
    for (int r = 0; r < N; r++) {
        for (int d = 0; d < N; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

int main() {
    printf("The Sudoku puzzle, a canvas of numbers:\n");
    printGrid(grid);
    printf("\nSolving the Sudoku...\n");

    if (solveSudoku(grid)) {
        printf("\nThe solution found, a symphony of numbers:\n");
        printGrid(grid);
    } else {
        printf("No solution exists, a heartbreaking farewell.\n");
    }
    return 0;
}