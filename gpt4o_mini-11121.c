//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 9

// Function Prototypes
void printGrid(int grid[SIZE][SIZE]);
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col);
bool isFull(int grid[SIZE][SIZE]);
void fillGrid(int grid[SIZE][SIZE]);
void copyGrid(int from[SIZE][SIZE], int to[SIZE][SIZE]);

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

    printf("Sudoku Grid Before Solving:\n");
    printGrid(grid);
    
    if (solveSudoku(grid)) {
        printf("\nSudoku Grid After Solving:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists.\n");
    }

    return 0;
}

void printGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num || 
            grid[3 * (row / 3) + x / 3][3 * (col / 3) + x % 3] == num) {
            return false;
        }
    }
    return true;
}

bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true;
            }
        }
    }
    return false;
}

bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;

    if (!findEmptyLocation(grid, &row, &col)) {
        return true; // Puzzle solved
    }
    
    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;
            if (solveSudoku(grid)) {
                return true;
            }
            grid[row][col] = 0; // Backtrack
        }
    }
    return false; // Trigger backtracking
}

// Function to fill the grid with random numbers if required
void fillGrid(int grid[SIZE][SIZE]) {
    // Placeholder function to randomly fill the grid
}

// Utility to copy grid - helpful for testing or backup
void copyGrid(int from[SIZE][SIZE], int to[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            to[i][j] = from[i][j];
        }
    }
}