//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// Function to solve a Sudoku puzzle
void solveSudoku(int puzzle[][9]) {
    int row, col, num, found;
    
    // Iterate through the puzzle matrix
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            // If the current cell is empty, find a valid number to fill it
            if (puzzle[row][col] == 0) {
                // Check rows, columns, and sub-squares for a valid number
                found = 0;
                for (num = 1; num <= 9; num++) {
                    if (checkRow(puzzle, row, num) &&
                        checkCol(puzzle, col, num) &&
                        checkSubsquare(puzzle, row, col, num)) {
                        puzzle[row][col] = num;
                        found = 1;
                        break;
                    }
                }
                
                if (!found) {
                    printf("No solution found\n");
                    return;
                }
            }
        }
    }
    
    printf("Solution found!\n");
}

// Function to check if a number is valid in a specific row
int checkRow(int puzzle[][9], int row, int num) {
    int col;
    
    // Iterate through the row and check for duplicates
    for (col = 0; col < 9; col++) {
        if (puzzle[row][col] == num) {
            return 0;
        }
    }
    
    return 1;
}

// Function to check if a number is valid in a specific column
int checkCol(int puzzle[][9], int col, int num) {
    int row;
    
    // Iterate through the column and check for duplicates
    for (row = 0; row < 9; row++) {
        if (puzzle[row][col] == num) {
            return 0;
        }
    }
    
    return 1;
}

// Function to check if a number is valid in a specific square
int checkSubsquare(int puzzle[][9], int row, int col, int num) {
    int subrow, subcol;
    
    // Calculate the sub-square coordinates
    subrow = row - row % 3;
    subcol = col - col % 3;
    
    // Iterate through the sub-square and check for duplicates
    for (subrow = 0; subrow < 3; subrow++) {
        for (subcol = 0; subcol < 3; subcol++) {
            if (puzzle[subrow*3 + subcol][subrow*3 + subcol] == num) {
                return 0;
            }
        }
    }
    
    return 1;
}

// Function to print the Sudoku puzzle matrix
void printSudoku(int puzzle[][9]) {
    int row, col;
    
    // Iterate through the puzzle matrix and print each cell
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            printf("%d ", puzzle[row][col]);
        }
        printf("\n");
    }
}

int main() {
    int puzzle[9][9] = {{0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0},
                        {0, 0, 0, 0, 0, 0, 0, 0, 0}};
    
    // Call the solveSudoku function to solve the puzzle
    solveSudoku(puzzle);
    
    // Print the solved puzzle
    printf("Solved Sudoku:\n");
    printSudoku(puzzle);
    
    return 0;
}