//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: funny
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9
#define EMPTY 0

void printSudoku(int grid[SIZE][SIZE]);
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int grid[SIZE][SIZE]);
bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col);

int main() {
    int grid[SIZE][SIZE] = {
        {5, 3, EMPTY, EMPTY, 7, EMPTY, EMPTY, EMPTY, EMPTY},
        {6, EMPTY, EMPTY, 1, 9, 5, EMPTY, EMPTY, EMPTY},
        {EMPTY, 9, 8, EMPTY, EMPTY, EMPTY, EMPTY, 6, EMPTY},
        {8, EMPTY, EMPTY, EMPTY, 6, EMPTY, EMPTY, EMPTY, 3},
        {4, EMPTY, EMPTY, 8, EMPTY, 3, EMPTY, EMPTY, 1},
        {7, EMPTY, EMPTY, EMPTY, 2, EMPTY, EMPTY, EMPTY, 6},
        {EMPTY, 6, EMPTY, EMPTY, EMPTY, EMPTY, 2, 8, EMPTY},
        {EMPTY, EMPTY, EMPTY, 4, 1, 9, EMPTY, EMPTY, 5},
        {EMPTY, EMPTY, EMPTY, EMPTY, 8, EMPTY, EMPTY, 7, 9}
    };

    printf("Welcome to the world of Sudoku! Prepare to solve this puzzle of joy! \n");
    printf("Here’s your Sudoku grid:\n");
    printSudoku(grid);

    if (solveSudoku(grid)) {
        printf("Hurrah! The Sudoku magic has worked! 🎉 Here’s the solved puzzle:\n");
        printSudoku(grid);
    } else {
        printf("Alas! Even the best wizards couldn’t solve this puzzle! 🥺\n");
    }

    return 0;
}

void printSudoku(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int x = 0; x < SIZE; x++) {
        // Check if the number already exists in current row or column
        if (grid[row][x] == num || grid[x][col] == num) {
            return false; // Nope, not safe here!
        }
    }
    
    // Check which 'magical' 3x3 box this square is located in
    int startRow = row - row % 3, startCol = col - col % 3;    
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[i + startRow][j + startCol] == num) {
                return false; // Here be dragons! 🐉 
            }
        }
    }
    return true; // Safe! A treasure can be buried here! 💎
}

bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;

    // We need to find an unfilled location in the grid
    if (!findEmptyLocation(grid, &row, &col)) {
        return true; // If there are no empty spots, the puzzle is solved! 🎉
    }

    // We’ll try to plug numbers 1-9 into the empty spot
    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Placing the number like it belongs there!
            if (solveSudoku(grid)) {
                return true; // The plot thickens! Progress has been made!
            }
            
            grid[row][col] = EMPTY; // Oops, just kidding! Backtrack time! 
        }
    }
    return false; // This branch is a dead end; off we go! 🚪
}

bool findEmptyLocation(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == EMPTY) {
                return true; // Cold case? Nope! Found an empty one! 🔍
            }
        }
    }
    return false; // No empty locations left, what a plot twist! 🎭
}