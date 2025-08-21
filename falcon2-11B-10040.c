//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to solve a Sudoku puzzle
void solveSudoku(int sudoku[9][9]) {
    // Find the first empty cell
    int row = 0;
    int col = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (sudoku[i][j] == 0) {
                row = i;
                col = j;
                break;
            }
        }
    }
    
    // If no empty cell found, puzzle is solved
    if (row == 0 && col == 0) {
        printf("Sudoku puzzle is solved.\n");
        return;
    }
    
    // Find possible digits for the empty cell
    int possibleDigits[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    possibleDigits[sudoku[row][col]] = 0;
    
    // Check each digit and see if it is valid
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (sudoku[i][j] == 0) {
                continue;
            }
            int digit = sudoku[i][j];
            if (digit!= 0) {
                possibleDigits[digit] = 0;
            }
        }
    }
    
    // Check if the empty cell has a valid digit
    for (int i = 0; i < 10; i++) {
        if (possibleDigits[i]!= 0) {
            int digit = i + 1;
            if (isValidSudoku(sudoku, row, col, digit)) {
                sudoku[row][col] = digit;
                solveSudoku(sudoku);
                sudoku[row][col] = 0;
                break;
            }
        }
    }
}

// Check if a digit is valid in a given cell
int isValidSudoku(int sudoku[9][9], int row, int col, int digit) {
    // Check row
    for (int i = 0; i < 9; i++) {
        if (sudoku[row][i] == digit) {
            return 0;
        }
    }
    
    // Check column
    for (int i = 0; i < 9; i++) {
        if (sudoku[i][col] == digit) {
            return 0;
        }
    }
    
    // Check 3x3 subgrid
    int subgridRow = (row / 3) * 3;
    int subgridCol = (col / 3) * 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sudoku[subgridRow + i][subgridCol + j] == digit) {
                return 0;
            }
        }
    }
    
    // Digit is valid
    return 1;
}

int main() {
    int sudoku[9][9] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0}
    };
    
    solveSudoku(sudoku);
    
    return 0;
}