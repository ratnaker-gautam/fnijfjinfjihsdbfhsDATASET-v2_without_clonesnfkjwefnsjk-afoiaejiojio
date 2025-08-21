//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: authentic
/*
 * Sudoku Solver
 *
 * This program solves a Sudoku puzzle using a backtracking algorithm.
 */

#include <stdio.h>
#include <stdbool.h>

// Define the size of the Sudoku grid
#define N 9

// Define the structure for a Sudoku grid
struct Sudoku {
    int grid[N][N];
};

// Define a function to print a Sudoku grid
void print_grid(struct Sudoku *s) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", s->grid[i][j]);
        }
        printf("\n");
    }
}

// Define a function to check if a number is already present in a row
bool is_present_in_row(struct Sudoku *s, int row, int num) {
    for (int i = 0; i < N; i++) {
        if (s->grid[row][i] == num) {
            return true;
        }
    }
    return false;
}

// Define a function to check if a number is already present in a column
bool is_present_in_col(struct Sudoku *s, int col, int num) {
    for (int i = 0; i < N; i++) {
        if (s->grid[i][col] == num) {
            return true;
        }
    }
    return false;
}

// Define a function to check if a number is already present in a 3x3 sub-grid
bool is_present_in_subgrid(struct Sudoku *s, int row, int col, int num) {
    int subgrid_row = (row / 3) * 3;
    int subgrid_col = (col / 3) * 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (s->grid[subgrid_row + i][subgrid_col + j] == num) {
                return true;
            }
        }
    }
    return false;
}

// Define a function to check if a number is a valid choice for a cell
bool is_valid_choice(struct Sudoku *s, int row, int col, int num) {
    return !is_present_in_row(s, row, num) && !is_present_in_col(s, col, num) && !is_present_in_subgrid(s, row, col, num);
}

// Define a function to solve a Sudoku puzzle using backtracking
void solve_sudoku(struct Sudoku *s) {
    // Find the first empty cell
    int row, col;
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (s->grid[row][col] == 0) {
                break;
            }
        }
        if (col == N) {
            continue;
        }
        break;
    }
    if (row == N) {
        // The puzzle is solved
        print_grid(s);
        return;
    }

    // Try all possible values for the current cell
    for (int num = 1; num <= 9; num++) {
        if (is_valid_choice(s, row, col, num)) {
            // Make the choice and recurse
            s->grid[row][col] = num;
            solve_sudoku(s);
            // Backtrack and try a different choice
            s->grid[row][col] = 0;
        }
    }
}

// Driver code
int main() {
    struct Sudoku s = {
        .grid = {
            { 3, 0, 6, 5, 0, 8, 4, 0, 0 },
            { 5, 2, 0, 0, 0, 0, 0, 0, 0 },
            { 0, 8, 7, 0, 0, 0, 0, 3, 1 },
            { 0, 0, 3, 0, 1, 0, 0, 8, 0 },
            { 9, 0, 0, 8, 6, 3, 0, 0, 5 },
            { 0, 5, 0, 0, 9, 0, 6, 0, 0 },
            { 1, 3, 0, 0, 0, 0, 2, 5, 0 },
            { 0, 0, 0, 0, 0, 0, 0, 7, 4 },
            { 0, 0, 5, 2, 0, 6, 3, 0, 0 },
        },
    };

    solve_sudoku(&s);

    return 0;
}