//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 9
#define COLS 9

// Function to solve Sudoku puzzle
void solveSudoku(int sudoku[ROWS][COLS]) {
    int row, col;
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            // Check if the cell is empty
            if (sudoku[row][col] == 0) {
                // Find the empty cell
                for (int i = 0; i < ROWS; i++) {
                    for (int j = 0; j < COLS; j++) {
                        if (sudoku[i][j] == 0) {
                            sudoku[row][col] = i * COLS + j;
                            return;
                        }
                    }
                }
            }
        }
    }
}

// Function to print Sudoku puzzle
void printSudoku(int sudoku[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d", sudoku[i][j]);
            if (j == COLS - 1) {
                printf("\n");
            } else {
                printf(" ");
            }
        }
    }
}

int main() {
    int sudoku[ROWS][COLS];

    // Create a partially filled Sudoku puzzle
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == 0 || j == 0 || i == 3 || j == 3) {
                sudoku[i][j] = 1;
            } else if (i == 1 || i == 4 || j == 1 || j == 4) {
                sudoku[i][j] = 2;
            } else if (i == 2 || i == 5 || j == 2 || j == 5) {
                sudoku[i][j] = 3;
            } else if (i == 6 || i == 7 || j == 6 || j == 7) {
                sudoku[i][j] = 4;
            } else if (i == 8 || i == 0 || j == 8 || j == 0) {
                sudoku[i][j] = 5;
            } else if (i == 1 || i == 2 || j == 1 || j == 2) {
                sudoku[i][j] = 6;
            } else if (i == 3 || i == 4 || j == 3 || j == 4) {
                sudoku[i][j] = 7;
            } else if (i == 5 || i == 6 || j == 5 || j == 6) {
                sudoku[i][j] = 8;
            } else if (i == 7 || i == 8 || j == 7 || j == 8) {
                sudoku[i][j] = 9;
            }
        }
    }

    // Print the partially filled Sudoku puzzle
    printf("Partially filled Sudoku puzzle:\n");
    printSudoku(sudoku);

    // Solve the Sudoku puzzle
    solveSudoku(sudoku);

    // Print the solved Sudoku puzzle
    printf("\nSolved Sudoku puzzle:\n");
    printSudoku(sudoku);

    return 0;
}