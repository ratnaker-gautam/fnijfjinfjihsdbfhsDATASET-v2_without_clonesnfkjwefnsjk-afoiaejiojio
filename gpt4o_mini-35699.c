//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: safe
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// Function prototypes
void print_grid(int grid[SIZE][SIZE]);
bool find_empty_location(int grid[SIZE][SIZE], int *row, int *col);
bool is_safe(int grid[SIZE][SIZE], int row, int col, int num);
bool solve_sudoku(int grid[SIZE][SIZE]);
bool is_in_row(int grid[SIZE][SIZE], int row, int num);
bool is_in_col(int grid[SIZE][SIZE], int col, int num);
bool is_in_box(int grid[SIZE][SIZE], int startRow, int startCol, int num);

int main() {
    int grid[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    if (solve_sudoku(grid)) {
        printf("Solved Sudoku:\n");
        print_grid(grid);
    } else {
        printf("No solution exists");
    }
    return 0;
}

// Function to print the Sudoku grid
void print_grid(int grid[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            printf("%d ", grid[row][col]);
        }
        printf("\n");
    }
}

// Function to find an empty location in the Sudoku grid
bool find_empty_location(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == 0)
                return true;
        }
    }
    return false;
}

// Checks if a number can be placed in the given row
bool is_in_row(int grid[SIZE][SIZE], int row, int num) {
    for (int col = 0; col < SIZE; col++) {
        if (grid[row][col] == num)
            return true;
    }
    return false;
}

// Checks if a number can be placed in the given column
bool is_in_col(int grid[SIZE][SIZE], int col, int num) {
    for (int row = 0; row < SIZE; row++) {
        if (grid[row][col] == num)
            return true;
    }
    return false;
}

// Checks if a number can be placed in the 3x3 box
bool is_in_box(int grid[SIZE][SIZE], int startRow, int startCol, int num) {
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (grid[row + startRow][col + startCol] == num)
                return true;
        }
    }
    return false;
}

// Determines if placing a number is safe in the grid
bool is_safe(int grid[SIZE][SIZE], int row, int col, int num) {
    return !is_in_row(grid, row, num) &&
           !is_in_col(grid, col, num) &&
           !is_in_box(grid, row - row % 3, col - col % 3, num);
}

// Recursive backtracking function to solve Sudoku
bool solve_sudoku(int grid[SIZE][SIZE]) {
    int row, col;
    if (!find_empty_location(grid, &row, &col))
        return true; // Solved

    for (int num = 1; num <= SIZE; num++) {
        if (is_safe(grid, row, col, num)) {
            grid[row][col] = num;

            if (solve_sudoku(grid))
                return true;

            grid[row][col] = 0; // Backtrack
        }
    }
    return false; // Trigger backtracking
}