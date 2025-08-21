//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: funny
#include <stdio.h>
#include <stdbool.h>

#define N 9

// Declare the Sudoku puzzle (with some "exotic" initial values)
int sudoku[N][N] = {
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

// Check if the number is okay to place in the given row
bool isSafeInRow(int row, int num) {
    for (int col = 0; col < N; col++) {
        if (sudoku[row][col] == num) {
            printf("Oh no! The number %d is already chilling in row %d, man!\n", num, row);
            return false;
        }
    }
    return true;
}

// Check if the number fits into the given column
bool isSafeInCol(int col, int num) {
    for (int row = 0; row < N; row++) {
        if (sudoku[row][col] == num) {
            printf("Oops! The number %d is partying in column %d already!\n", num, col);
            return false;
        }
    }
    return true;
}

// Check if the number is grooving in its 3x3 box
bool isSafeInBox(int startRow, int startCol, int num) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (sudoku[row + startRow][col + startCol] == num) {
                printf("Oh snap! The number %d is crashing the party in box starting at (%d,%d)!\n", num, startRow, startCol);
                return false;
            }
        }
    }
    return true;
}

// Check if the number can be placed safely
bool isSafe(int row, int col, int num) {
    return isSafeInRow(row, num) &&
           isSafeInCol(col, num) &&
           isSafeInBox(row - row%3, col - col%3, num);
}

// Find an empty spot, or as we like to call it, “a gap needing filling”
bool findEmptyLocation(int *row, int *col) {
    for (*row = 0; *row < N; (*row)++) {
        for (*col = 0; *col < N; (*col)++) {
            if (sudoku[*row][*col] == 0) {
                printf("Found an empty spot at (%d,%d)! Time to fill it!\n", *row, *col);
                return true;
            }
        }
    }
    return false;
}

// The Sudoku solution algorithm: Dance party of numbers!
bool solveSudoku() {
    int row, col;
    
    if (!findEmptyLocation(&row, &col)) {
        printf("Hurray! We filled the entire thing! 🎉\n");
        return true; // Puzzle solved
    }

    // Try to place numbers 1 to 9 and party with them!
    for (int num = 1; num <= 9; num++) {
        if (isSafe(row, col, num)) {
            printf("Trying number %d at (%d,%d)...\n", num, row, col);
            sudoku[row][col] = num; // Place the number gingerly

            if (solveSudoku()) {
                return true; // if we’re successful, keep the party going!
            }

            // Undo the move, not everything works out at the party!
            sudoku[row][col] = 0; 
            printf("Number %d at (%d,%d) didn’t work out. 😢\n", num, row, col);
        }
    }
    return false; // This number won’t work, back to the drawing board!
}

// Pretty print the Sudoku grid with sparkles! ✨
void printGrid() {
    printf("Here's the current state of the Sudoku party:\n");
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", sudoku[row][col]);
        }
        printf("\n");
    }
}

int main() {
    printf("Welcome to the Sudoku Solver! 🎊 Let’s get groovy with numbers!\n");
    printf("Initial Sudoku Grid:\n");
    printGrid();

    if (solveSudoku() == true) {
        printf("Success! 🎉 The Sudoku puzzle has been solved:\n");
        printGrid();
    } else {
        printf("Oh no! The Sudoku puzzle is unsolvable! 🚫\n");
    }

    return 0;
}