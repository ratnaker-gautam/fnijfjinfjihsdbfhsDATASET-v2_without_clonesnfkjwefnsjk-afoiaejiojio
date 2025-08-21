//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUDOKU_SIZE 9

// Function to check if a number is safe to place in a cell
int is_safe(int grid[SUDOKU_SIZE][SUDOKU_SIZE], int row, int col, int num) {
    // Check the row
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }

    // Check the column
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }

    // Check the 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }

    // The number is safe to place
    return 1;
}

// Function to solve the Sudoku puzzle
int solve_sudoku(int grid[SUDOKU_SIZE][SUDOKU_SIZE]) {
    // Get the next empty cell
    int row, col;
    if (!find_empty_cell(grid, &row, &col)) {
        return 1;  // The puzzle is solved
    }

    // Try all possible numbers for the empty cell
    for (int num = 1; num <= SUDOKU_SIZE; num++) {
        if (is_safe(grid, row, col, num)) {
            // Place the number in the cell
            grid[row][col] = num;

            // Recursively solve the rest of the puzzle
            if (solve_sudoku(grid)) {
                return 1;  // The puzzle is solved
            }

            // If the puzzle is not solved, remove the number from the cell
            grid[row][col] = 0;
        }
    }

    // No solution found
    return 0;
}

// Function to find the next empty cell in the Sudoku puzzle
int find_empty_cell(int grid[SUDOKU_SIZE][SUDOKU_SIZE], int *row, int *col) {
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        for (int j = 0; j < SUDOKU_SIZE; j++) {
            if (grid[i][j] == 0) {
                *row = i;
                *col = j;
                return 1;  // Found an empty cell
            }
        }
    }

    // No empty cell found
    return 0;
}

// Function to print the Sudoku puzzle
void print_sudoku(int grid[SUDOKU_SIZE][SUDOKU_SIZE]) {
    for (int i = 0; i < SUDOKU_SIZE; i++) {
        for (int j = 0; j < SUDOKU_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Define the Sudoku puzzle
    int grid[SUDOKU_SIZE][SUDOKU_SIZE] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 1},
        {9, 0, 0, 0, 4, 0, 0, 0, 5},
        {0, 0, 8, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 8, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 7, 0, 0},
        {5, 0, 0, 0, 3, 0, 0, 0, 8},
        {1, 0, 2, 8, 0, 6, 3, 0, 4}
    };

    // Solve the Sudoku puzzle
    if (solve_sudoku(grid)) {
        // Print the solved Sudoku puzzle
        print_sudoku(grid);
    } else {
        printf("No solution found.\n");
    }

    return 0;
}