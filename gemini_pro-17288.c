//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Size of the Sudoku grid
#define N 9

// Function to print the Sudoku grid
void print_grid(int grid[][N]) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

// Function to check if the number is safe to place in the grid
bool is_safe(int grid[][N], int row, int col, int num) {
    // Check the row
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num) {
            return false;
        }
    }

    // Check the column
    for (int i = 0; i < N; i++) {
        if (grid[i][col] == num) {
            return false;
        }
    }

    // Check the box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = 3 * box_row; i < 3 * box_row + 3; i++) {
        for (int j = 3 * box_col; j < 3 * box_col + 3; j++) {
            if (grid[i][j] == num) {
                return false;
            }
        }
    }

    // If all checks pass, the number is safe to place
    return true;
}

// Function to solve the Sudoku grid
bool solve_sudoku(int grid[][N], int row, int col) {
    // If we have reached the end of the grid, the puzzle is solved
    if (row == N - 1 && col == N) {
        return true;
    }

    // If we have reached the end of a row, move to the next row
    if (col == N) {
        row++;
        col = 0;
    }

    // If the current cell is already filled, move to the next cell
    if (grid[row][col] != 0) {
        return solve_sudoku(grid, row, col + 1);
    }

    // Try all possible numbers for the current cell
    for (int num = 1; num <= N; num++) {
        if (is_safe(grid, row, col, num)) {
            grid[row][col] = num;

            // Recursively solve the rest of the grid
            if (solve_sudoku(grid, row, col + 1)) {
                return true;
            }

            // If the recursion fails, reset the current cell to 0
            grid[row][col] = 0;
        }
    }

    // If no number can be placed in the current cell, the puzzle is unsolvable
    return false;
}

// Function to check if the Sudoku grid is valid
bool is_valid_sudoku(int grid[][N]) {
    // Check each row
    for (int row = 0; row < N; row++) {
        int row_sum = 0;
        for (int col = 0; col < N; col++) {
            row_sum += grid[row][col];
        }
        if (row_sum != 45) {
            return false;
        }
    }

    // Check each column
    for (int col = 0; col < N; col++) {
        int col_sum = 0;
        for (int row = 0; row < N; row++) {
            col_sum += grid[row][col];
        }
        if (col_sum != 45) {
            return false;
        }
    }

    // Check each box
    for (int box_row = 0; box_row < 3; box_row++) {
        for (int box_col = 0; box_col < 3; box_col++) {
            int box_sum = 0;
            for (int row = 3 * box_row; row < 3 * box_row + 3; row++) {
                for (int col = 3 * box_col; col < 3 * box_col + 3; col++) {
                    box_sum += grid[row][col];
                }
            }
            if (box_sum != 45) {
                return false;
            }
        }
    }

    // If all checks pass, the grid is valid
    return true;
}

// Function to generate a random Sudoku grid
void generate_sudoku(int grid[][N]) {
    // Initialize the grid with zeros
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            grid[row][col] = 0;
        }
    }

    // Place a random number in the top-left corner
    grid[0][0] = rand() % N + 1;

    // Recursively fill the rest of the grid
    solve_sudoku(grid, 0, 1);
}

// Main function
int main() {
    // Create a Sudoku grid
    int grid[N][N];

    // Generate a random Sudoku grid
    generate_sudoku(grid);

    // Print the Sudoku grid
    printf("Generated Sudoku grid:\n");
    print_grid(grid);

    // Check if the Sudoku grid is valid
    if (is_valid_sudoku(grid)) {
        printf("The Sudoku grid is valid.\n");
    } else {
        printf("The Sudoku grid is invalid.\n");
    }

    // Solve the Sudoku grid
    if (solve_sudoku(grid, 0, 0)) {
        printf("Solved Sudoku grid:\n");
        print_grid(grid);
    } else {
        printf("The Sudoku grid is unsolvable.\n");
    }

    return 0;
}