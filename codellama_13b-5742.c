//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: imaginative
// Sudoku Solver in C

#include <stdio.h>
#include <stdlib.h>

// Define a 9x9 grid for the Sudoku board
int grid[9][9];

// Function to print the Sudoku board
void print_board() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is already present in a row, column, or sub-grid
int check_number(int row, int col, int num) {
    // Check row
    for (int i = 0; i < 9; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < 9; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }

    // Check sub-grid
    int sub_grid_row = row - row % 3;
    int sub_grid_col = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grid[sub_grid_row + i][sub_grid_col + j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku board
void solve_sudoku() {
    // Find the first empty cell
    int row = 0;
    int col = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (grid[i][j] == 0) {
                row = i;
                col = j;
                break;
            }
        }
    }

    // If no empty cell found, the Sudoku is solved
    if (row == 9 && col == 9) {
        print_board();
        return;
    }

    // Try all numbers from 1 to 9 for the empty cell
    for (int num = 1; num <= 9; num++) {
        if (check_number(row, col, num)) {
            grid[row][col] = num;
            solve_sudoku();
            grid[row][col] = 0;
        }
    }
}

int main() {
    // Initialize the Sudoku board with 0s
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            grid[i][j] = 0;
        }
    }

    // Fill in the known numbers in the Sudoku board
    grid[0][0] = 5;
    grid[0][1] = 3;
    grid[0][4] = 7;
    grid[1][0] = 6;
    grid[1][3] = 1;
    grid[1][4] = 9;
    grid[1][5] = 5;
    grid[2][1] = 9;
    grid[2][2] = 8;
    grid[2][7] = 6;
    grid[3][0] = 8;
    grid[3][4] = 6;
    grid[3][8] = 3;
    grid[4][0] = 4;
    grid[4][3] = 8;
    grid[4][5] = 3;
    grid[4][8] = 1;
    grid[5][0] = 7;
    grid[5][4] = 2;
    grid[5][5] = 6;
    grid[5][8] = 8;
    grid[6][1] = 2;
    grid[6][2] = 8;
    grid[6][7] = 3;
    grid[7][1] = 1;
    grid[7][2] = 9;
    grid[7][3] = 5;
    grid[7][4] = 9;
    grid[8][0] = 9;
    grid[8][4] = 8;
    grid[8][7] = 1;
    grid[8][8] = 6;

    // Solve the Sudoku board
    solve_sudoku();

    return 0;
}