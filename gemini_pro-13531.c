//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define N 9

// sudoku board
int grid[N][N];

// function to print the sudoku board
void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// function to check if a number is safe to put in the grid
int is_safe(int row, int col, int num) {
    // check row
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }

    // check column
    for (int j = 0; j < N; j++) {
        if (grid[j][col] == num) {
            return 0;
        }
    }

    // check box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = 3 * box_row; i < 3 * box_row + 3; i++) {
        for (int j = 3 * box_col; j < 3 * box_col + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// function to solve the sudoku puzzle
int solve_sudoku() {
    int row, col;

    // find an empty cell
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                goto found;
            }
        }
    }

    return 1; // no empty cells found, puzzle is solved

found:
    // try all possible numbers for the empty cell
    for (int num = 1; num <= N; num++) {
        if (is_safe(row, col, num)) {
            grid[row][col] = num;

            // recursively solve the rest of the puzzle
            if (solve_sudoku()) {
                return 1; // puzzle solved
            }

            // if the rest of the puzzle cannot be solved, reset the cell to 0
            grid[row][col] = 0;
        }
    }

    return 0; // no solution found
}

// main function
int main() {
    // initialize the sudoku board
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    // get the input sudoku board from the user
    printf("Enter the sudoku puzzle:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            scanf("%d ", &grid[i][j]);
        }
    }

    // solve the sudoku puzzle
    if (solve_sudoku()) {
        printf("The solved sudoku puzzle is:\n");
        print_grid();
    } else {
        printf("No solution found.\n");
    }

    return 0;
}