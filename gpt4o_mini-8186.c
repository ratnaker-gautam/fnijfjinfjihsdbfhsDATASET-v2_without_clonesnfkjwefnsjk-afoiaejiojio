//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: shape shifting
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// Function prototypes
void printGrid(int grid[SIZE][SIZE]);
bool findEmptyCell(int grid[SIZE][SIZE], int *row, int *col);
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);

// Main function
int main() {
    int grid[SIZE][SIZE] = {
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

    printf("Original Sudoku Puzzle:\n");
    printGrid(grid);
    printf("\nAttempting to Solve...\n");
    
    if (solveSudoku(grid)) {
        printf("Solved Sudoku Puzzle:\n");
        printGrid(grid);
    } else {
        printf("No solution exists!\n");
    }

    return 0;
}

// Function to print the Sudoku grid
void printGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

// Function to find an empty cell in the grid
bool findEmptyCell(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true;
            }
        }
    }
    return false;
}

// Function to check if a number can be placed in a specific cell
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num ||
            grid[row - row % 3 + x / 3][col - col % 3 + x % 3] == num) {
            return false;
        }
    }
    return true;
}

// Function to solve the Sudoku using backtracking
bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;
    
    // If there's no empty cell left, we are done
    if (!findEmptyCell(grid, &row, &col)) {
        return true;
    }

    // Try possible numbers in this empty cell
    for (int num = 1; num <= SIZE; num++) {
        // Check if it's safe to place the number
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Place the number
            
            // Recur to check if placing number leads to a solution
            if (solveSudoku(grid)) {
                return true;
            }
            grid[row][col] = 0; // Reset, backtrack
        }
    }
    
    return false; // Trigger backtracking
}