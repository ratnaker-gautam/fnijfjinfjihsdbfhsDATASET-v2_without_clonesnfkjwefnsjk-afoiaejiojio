//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: cheerful
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9  // The size of the Sudoku grid (9x9)
#define UNASSIGNED 0  // The value representing an unassigned cell

// Function prototypes
void printGrid(int grid[SIZE][SIZE]);
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col);
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);

// The main function that drives the program
int main() {
    // A cheerful and colorful welcome message!
    printf("🎉 Welcome to the Cheerful Sudoku Solver! 🎉\n");
    printf("🌈 Let's solve a Sudoku puzzle together! 🌈\n");

    // A sample Sudoku puzzle with some numbers pre-filled
    int grid[SIZE][SIZE] = {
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

    printf("Here is your puzzle:\n");
    printGrid(grid);

    // Start the solving process
    if (solveSudoku(grid)) {
        printf("\n🎉 Hooray! We've solved the Sudoku! 🎉\n");
        printGrid(grid);
    } else {
        printf("\n😢 Oh no! This Sudoku puzzle has no solution! 😢\n");
    }

    return 0;
}

// Function to print Sudoku grid with a cheerful format
void printGrid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (grid[row][col] == UNASSIGNED) {
                printf(". ");  // Use '.' for unassigned cells
            } else {
                printf("%d ", grid[row][col]);
            }
        }
        printf("\n");  // New line after each row
    }
    printf("\n");
}

// Function to find an empty location in the grid
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == UNASSIGNED) {
                return true;  // Found an empty location
            }
        }
    }
    return false;  // No empty location found
}

// Function to check if it's safe to place a number in the given location
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    // Check the row
    for (int x = 0; x < SIZE; x++) {
        if (grid[row][x] == num) {
            return false;  // Number found in row!
        }
    }
    // Check the column
    for (int x = 0; x < SIZE; x++) {
        if (grid[x][col] == num) {
            return false;  // Number found in column!
        }
    }
    // Check the 3x3 sub-grid
    int startRow = row - row % 3, startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false;  // Number found in 3x3 grid!
            }
        }
    }
    return true;  // Safe to place the number!
}

// Function to solve the Sudoku using backtracking
bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;
    // Check if there's an empty location
    if (!findEmptyLocation(grid, &row, &col)) {
        return true;  // Puzzle solved!
    }
    // Try numbers from 1 to 9
    for (int num = 1; num <= 9; num++) {
        // Check if it's safe to place the number
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num;  // Place the number

            // Recursively attempt to solve the puzzle
            if (solveSudoku(grid)) {
                return true;  // Puzzle solved!
            }
            // Backtrack: if number doesn't work out, reset it
            grid[row][col] = UNASSIGNED;
        }
    }
    return false;  // Trigger backtracking
}