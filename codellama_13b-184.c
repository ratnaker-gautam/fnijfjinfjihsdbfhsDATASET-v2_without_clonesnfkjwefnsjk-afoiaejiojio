//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: unmistakable
// Unmistakable Sudoku Solver
#include <stdio.h>
#include <stdlib.h>

// Define the 9x9 Sudoku grid
int grid[9][9];

// Define the possible values for each cell
int values[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

// Define the rows, columns, and 3x3 subgrids for each cell
int rows[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
int cols[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
int subgrids[9][3] = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}, {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, {0, 4, 8}, {2, 4, 6}};

// Function to check if a value is already present in a row, column, or subgrid
int is_unique(int row, int col, int value) {
    // Check if the value is already present in the row
    for (int i = 0; i < 9; i++) {
        if (grid[row][i] == value) {
            return 0;
        }
    }

    // Check if the value is already present in the column
    for (int i = 0; i < 9; i++) {
        if (grid[i][col] == value) {
            return 0;
        }
    }

    // Check if the value is already present in the subgrid
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[subgrids[row][i]][subgrids[col][j]] == value) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku puzzle
void solve(int row, int col) {
    // Base case: If the puzzle is solved, print the solution and exit
    if (row == 9) {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
        exit(0);
    }

    // Check if the current cell is already filled
    if (grid[row][col] != 0) {
        // If the cell is filled, move on to the next cell
        solve(row, col + 1);
    } else {
        // If the cell is empty, try all possible values
        for (int i = 0; i < 9; i++) {
            if (is_unique(row, col, values[i])) {
                // If the value is unique, fill the cell and solve the puzzle
                grid[row][col] = values[i];
                solve(row, col + 1);
            }
        }
    }
}

int main() {
    // Initialize the Sudoku grid
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            grid[i][j] = 0;
        }
    }

    // Fill the top-left corner with the given values
    grid[0][0] = 5;
    grid[0][1] = 3;
    grid[1][0] = 6;
    grid[1][1] = 7;
    grid[1][2] = 8;
    grid[2][0] = 1;
    grid[2][1] = 9;
    grid[2][2] = 5;
    grid[3][0] = 8;
    grid[3][1] = 5;
    grid[3][2] = 2;
    grid[4][0] = 9;
    grid[4][1] = 1;
    grid[4][2] = 3;

    // Solve the Sudoku puzzle
    solve(0, 0);

    return 0;
}