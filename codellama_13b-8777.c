//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: modular
/*
 * Sudoku Solver
 *
 * This program solves a Sudoku puzzle using a modular approach.
 * The program is written in C and uses a backtracking algorithm.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdbool.h>

// Function prototypes
void print_sudoku(int puzzle[9][9]);
bool check_row(int puzzle[9][9], int row, int num);
bool check_col(int puzzle[9][9], int col, int num);
bool check_subgrid(int puzzle[9][9], int row, int col, int num);
bool check_all(int puzzle[9][9], int row, int col, int num);
void solve_sudoku(int puzzle[9][9]);

// Main function
int main() {
    int puzzle[9][9] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    };

    solve_sudoku(puzzle);
    print_sudoku(puzzle);

    return 0;
}

// Function to print the Sudoku puzzle
void print_sudoku(int puzzle[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", puzzle[i][j]);
            if ((j + 1) % 3 == 0) {
                printf("| ");
            }
        }
        printf("\n");
        if ((i + 1) % 3 == 0) {
            printf("----------------------\n");
        }
    }
}

// Function to check if a number is already present in a row
bool check_row(int puzzle[9][9], int row, int num) {
    for (int i = 0; i < 9; i++) {
        if (puzzle[row][i] == num) {
            return true;
        }
    }
    return false;
}

// Function to check if a number is already present in a column
bool check_col(int puzzle[9][9], int col, int num) {
    for (int i = 0; i < 9; i++) {
        if (puzzle[i][col] == num) {
            return true;
        }
    }
    return false;
}

// Function to check if a number is already present in a subgrid
bool check_subgrid(int puzzle[9][9], int row, int col, int num) {
    int r = (row / 3) * 3;
    int c = (col / 3) * 3;
    for (int i = r; i < r + 3; i++) {
        for (int j = c; j < c + 3; j++) {
            if (puzzle[i][j] == num) {
                return true;
            }
        }
    }
    return false;
}

// Function to check if a number is already present in the puzzle
bool check_all(int puzzle[9][9], int row, int col, int num) {
    if (check_row(puzzle, row, num) || check_col(puzzle, col, num) || check_subgrid(puzzle, row, col, num)) {
        return true;
    }
    return false;
}

// Function to solve the Sudoku puzzle using backtracking
void solve_sudoku(int puzzle[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (puzzle[i][j] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (!check_all(puzzle, i, j, num)) {
                        puzzle[i][j] = num;
                        solve_sudoku(puzzle);
                        puzzle[i][j] = 0;
                    }
                }
                return;
            }
        }
    }
}