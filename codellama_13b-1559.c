//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: energetic
// Sudoku Solver in C
// by Anonymous

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define a struct to represent a Sudoku puzzle
struct Sudoku {
    int grid[9][9];
};

// Define a function to print the Sudoku puzzle
void printSudoku(struct Sudoku *sudoku) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", sudoku->grid[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Define a function to check if a number is present in a row
bool checkRow(struct Sudoku *sudoku, int row, int num) {
    for (int i = 0; i < 9; i++) {
        if (sudoku->grid[row][i] == num) {
            return true;
        }
    }
    return false;
}

// Define a function to check if a number is present in a column
bool checkCol(struct Sudoku *sudoku, int col, int num) {
    for (int i = 0; i < 9; i++) {
        if (sudoku->grid[i][col] == num) {
            return true;
        }
    }
    return false;
}

// Define a function to check if a number is present in a 3x3 sub-grid
bool checkSubgrid(struct Sudoku *sudoku, int row, int col, int num) {
    int r = row - row % 3;
    int c = col - col % 3;
    for (int i = r; i < r + 3; i++) {
        for (int j = c; j < c + 3; j++) {
            if (sudoku->grid[i][j] == num) {
                return true;
            }
        }
    }
    return false;
}

// Define a function to check if a number can be placed in a cell
bool checkCell(struct Sudoku *sudoku, int row, int col, int num) {
    return !checkRow(sudoku, row, num) && !checkCol(sudoku, col, num) && !checkSubgrid(sudoku, row, col, num);
}

// Define a function to solve a Sudoku puzzle
void solveSudoku(struct Sudoku *sudoku) {
    // Find the first empty cell
    int row, col;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (sudoku->grid[row][col] == 0) {
                break;
            }
        }
        if (col == 9) {
            return;
        }
    }

    // Try each number from 1 to 9
    for (int num = 1; num <= 9; num++) {
        if (checkCell(sudoku, row, col, num)) {
            sudoku->grid[row][col] = num;
            solveSudoku(sudoku);
            if (sudoku->grid[8][8] != 0) {
                return;
            }
            sudoku->grid[row][col] = 0;
        }
    }
}

int main() {
    // Create a Sudoku puzzle
    struct Sudoku sudoku = {{
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    }};

    // Print the initial Sudoku puzzle
    printSudoku(&sudoku);

    // Solve the Sudoku puzzle
    solveSudoku(&sudoku);

    // Print the solved Sudoku puzzle
    printSudoku(&sudoku);

    return 0;
}