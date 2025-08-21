//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 9

// Function to print the Sudoku grid
void printGrid(int grid[SIZE][SIZE]) {
    printf("Sudoku Grid:\n");
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf("%d ", grid[r][d]);
        }
        printf("\n");
    }
}

// Function to check if a number can be placed in a given position
bool canPlace(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num || grid[x][col] == num) {
            return false;
        }
    }
    
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int r = 0; r < 3; r++) {
        for (int d = 0; d < 3; d++) {
            if (grid[r + startRow][d + startCol] == num) {
                return false;
            }
        }
    }
    
    return true;
}

// Function to solve the Sudoku puzzle
bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;
    bool isEmpty = true;

    // Find an empty location
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) {
                isEmpty = false;
                break;
            }
        }
        if (!isEmpty) {
            break;
        }
    }

    // If there is no empty space, puzzle is solved
    if (isEmpty) {
        return true;
    }

    // Try digits from 1 to 9
    for (int num = 1; num <= SIZE; num++) {
        if (canPlace(grid, row, col, num)) {
            grid[row][col] = num;

            // Recur to see if solution can be reached
            if (solveSudoku(grid)) {
                return true;
            }

            // If it does not lead to a solution, backtrack
            grid[row][col] = 0;
        }
    }
    
    return false;
}

// Function to initialize the Sudoku grid
void initializeGrid(int grid[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            grid[r][d] = 0; // Filling grid with 0 indicates empty cell
        }
    }
}

// Function to fill the grid with some predefined values for testing
void fillGrid(int grid[SIZE][SIZE]) {
    int sample[SIZE][SIZE] = {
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
    
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            grid[r][d] = sample[r][d];
        }
    }
}

int main() {
    int grid[SIZE][SIZE];
    initializeGrid(grid);
    fillGrid(grid);

    printf("Original Sudoku:\n");
    printGrid(grid);
    
    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku:\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists!\n");
    }

    return 0;
}