//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

/*
* Global variables
*/
int grid[9][9]; // The Sudoku grid
int solutions;   // Counter for the number of solutions found

/*
* Forward declarations
*/
int is_valid_move(int row, int col, int val);
void solve_sudoku(int row, int col);

/*
* Main function
*/
int main() {
    // Initialize the grid
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            grid[i][j] = 0;
        }
    }

    // Read the grid from the user
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    // Solve the Sudoku puzzle
    solve_sudoku(0, 0);

    // Print the number of solutions found
    printf("Number of solutions: %d\n", solutions);

    return 0;
}

/*
* Function to check if a move is valid
*/
int is_valid_move(int row, int col, int val) {
    // Check if the value is already present in the row
    for (int i = 0; i < 9; i++) {
        if (grid[row][i] == val) {
            return 0;
        }
    }

    // Check if the value is already present in the column
    for (int i = 0; i < 9; i++) {
        if (grid[i][col] == val) {
            return 0;
        }
    }

    // Check if the value is already present in the 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (grid[i][j] == val) {
                return 0;
            }
        }
    }

    // The move is valid
    return 1;
}

/*
* Function to solve the Sudoku puzzle
*/
void solve_sudoku(int row, int col) {
    // Base case: we have reached the end of the grid
    if (row == 9) {
        solutions++;
        return;
    }

    // Recursive case: we have not reached the end of the grid
    if (grid[row][col] == 0) {
        // Try all possible values for the current cell
        for (int i = 1; i <= 9; i++) {
            if (is_valid_move(row, col, i)) {
                grid[row][col] = i;
                solve_sudoku(row + (col + 1) / 9, (col + 1) % 9);
                grid[row][col] = 0;
            }
        }
    } else {
        // Move to the next cell
        solve_sudoku(row + (col + 1) / 9, (col + 1) % 9);
    }
}