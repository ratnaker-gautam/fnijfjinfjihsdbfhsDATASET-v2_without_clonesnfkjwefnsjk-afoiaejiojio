//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: scientific
#include <stdio.h>
#include <stdbool.h>

// Function to solve a Sudoku puzzle
bool solve_sudoku(int board[9][9], int row, int col) {
    // Base case: if the current cell is solved
    if (board[row][col]!= 0) {
        return true;
    }

    // Iterate through all possible digits
    for (int digit = 1; digit <= 9; digit++) {
        // Check if the digit is valid in the current cell
        bool is_valid = true;

        // Check row
        for (int i = 0; i < 9; i++) {
            if (board[row][i] == digit || board[i][col] == digit) {
                is_valid = false;
                break;
            }
        }

        // Check column
        for (int i = 0; i < 9; i++) {
            if (board[i][col] == digit) {
                is_valid = false;
                break;
            }
        }

        // Check 3x3 subgrid
        int subgrid_row = (row / 3) * 3;
        int subgrid_col = (col / 3) * 3;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[subgrid_row + i][subgrid_col + j] == digit) {
                    is_valid = false;
                    break;
                }
            }
            if (!is_valid) {
                break;
            }
        }

        // If the digit is valid, set it as the solution
        if (is_valid) {
            board[row][col] = digit;

            // Recursive call to solve the next cell
            if (solve_sudoku(board, row, col + 1)) {
                return true;
            }

            // Backtrack if the solution is invalid
            board[row][col] = 0;
        }
    }

    // If no valid solution is found, return false
    return false;
}

// Function to print the Sudoku board
void print_sudoku(int board[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int board[9][9] = {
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

    int row = 0;
    int col = 0;

    if (solve_sudoku(board, row, col)) {
        printf("Solved!\n");
        print_sudoku(board);
    } else {
        printf("No solution found.\n");
    }

    return 0;
}