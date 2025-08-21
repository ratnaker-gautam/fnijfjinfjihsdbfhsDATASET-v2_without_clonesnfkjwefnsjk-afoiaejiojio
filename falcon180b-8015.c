//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define SIZE 9 // Size of the Sudoku grid

// Function to print the Sudoku grid
void printSudoku(char grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
int isValidInRow(char grid[SIZE][SIZE], int row, int num) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a column
int isValidInColumn(char grid[SIZE][SIZE], int col, int num) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a 3x3 box
int isValidInBox(char grid[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = row - row % 3; i < row + row % 3; i++) {
        for (j = col - col % 3; j < col + col % 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle
int solveSudoku(char grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == '.') {
                for (int num = 1; num <= 9; num++) {
                    if (isValidInRow(grid, i, num) && isValidInColumn(grid, j, num) && isValidInBox(grid, i - i % 3, j - j % 3, num)) {
                        grid[i][j] = num + '0';
                        if (solveSudoku(grid)) {
                            return 1;
                        } else {
                            grid[i][j] = '.';
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

// Main function
int main() {
    srand(time(NULL));
    char grid[SIZE][SIZE];
    int i, j;

    // Initialize the grid with random numbers
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 10 + '0';
        }
    }

    // Print the initial grid
    printf("Initial grid:\n");
    printSudoku(grid);

    // Solve the Sudoku puzzle
    if (solveSudoku(grid)) {
        printf("\nSolution:\n");
        printSudoku(grid);
    } else {
        printf("\nNo solution found.\n");
    }

    return 0;
}