//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
/*
 * Sudoku Solver in C
 *
 * This program uses a brute-force approach to solve Sudoku puzzles.
 * It starts by trying all possible values for the first empty cell,
 * and then recursively solving the remaining cells.
 *
 * Author: Alan Turing
 * Date: March 2023
 */

#include <stdio.h>

// Define the size of the Sudoku grid
#define SIZE 9

// Define the number of rows and columns in the Sudoku grid
#define ROWS 3
#define COLS 3

// Define the number of values in each cell
#define VALUES 9

// Define the Sudoku grid
int grid[SIZE][SIZE] = {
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

// Define a function to print the Sudoku grid
void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
            if ((j + 1) % COLS == 0) {
                printf("| ");
            }
        }
        printf("\n");
        if ((i + 1) % ROWS == 0) {
            printf("--------------------\n");
        }
    }
}

// Define a function to check if a cell is valid
int is_valid(int row, int col, int value) {
    // Check if the value is already in the row
    for (int i = 0; i < SIZE; i++) {
        if (grid[row][i] == value) {
            return 0;
        }
    }
    // Check if the value is already in the column
    for (int i = 0; i < SIZE; i++) {
        if (grid[i][col] == value) {
            return 0;
        }
    }
    // Check if the value is already in the 3x3 block
    int block_row = row - row % 3;
    int block_col = col - col % 3;
    for (int i = block_row; i < block_row + 3; i++) {
        for (int j = block_col; j < block_col + 3; j++) {
            if (grid[i][j] == value) {
                return 0;
            }
        }
    }
    return 1;
}

// Define a function to solve the Sudoku puzzle
void solve_sudoku() {
    // Find the first empty cell
    int row = 0;
    int col = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                row = i;
                col = j;
                break;
            }
        }
    }
    // If there are no empty cells, the puzzle is solved
    if (row == SIZE && col == SIZE) {
        print_grid();
        return;
    }
    // Try all possible values for the first empty cell
    for (int value = 1; value <= VALUES; value++) {
        if (is_valid(row, col, value)) {
            grid[row][col] = value;
            solve_sudoku();
            grid[row][col] = 0;
        }
    }
}

int main() {
    // Initialize the Sudoku grid
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    // Solve the Sudoku puzzle
    solve_sudoku();
    return 0;
}