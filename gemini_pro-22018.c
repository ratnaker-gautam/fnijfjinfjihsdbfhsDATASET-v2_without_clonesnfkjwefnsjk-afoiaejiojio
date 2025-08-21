//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#define N 9
#define NR 3
#define NC 3

// Sudoku puzzle
int grid[N][N] = {
    { 5, 3, 0, 0, 7, 0, 0, 0, 0 },
    { 6, 0, 0, 1, 9, 5, 0, 0, 0 },
    { 0, 9, 8, 0, 0, 0, 0, 6, 0 },
    { 8, 0, 0, 0, 6, 0, 0, 0, 3 },
    { 4, 0, 0, 8, 0, 3, 0, 0, 1 },
    { 7, 0, 0, 0, 2, 0, 0, 0, 6 },
    { 0, 6, 0, 0, 0, 0, 2, 8, 0 },
    { 0, 0, 0, 4, 1, 9, 0, 0, 5 },
    { 0, 0, 0, 0, 8, 0, 0, 7, 9 }
};

// Helper function to print the Sudoku puzzle
void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Helper function to check if a number is valid in a given row
int is_valid_in_row(int row, int num) {
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Helper function to check if a number is valid in a given column
int is_valid_in_column(int col, int num) {
    for (int i = 0; i < N; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Helper function to check if a number is valid in a given box
int is_valid_in_box(int row, int col, int num) {
    int box_row = row / NR;
    int box_col = col / NC;

    for (int i = box_row * NR; i < box_row * NR + NR; i++) {
        for (int j = box_col * NC; j < box_col * NC + NC; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Helper function to find an empty cell
int find_empty_cell(int* row, int* col) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }
    return 0;
}

// Recursive function to solve the Sudoku puzzle
int solve_sudoku() {
    int row, col;

    // If there are no empty cells, the puzzle is solved
    if (!find_empty_cell(&row, &col)) {
        return 1;
    }

    // Try all possible numbers for the empty cell
    for (int num = 1; num <= N; num++) {
        // If the number is valid in the row, column, and box, then assign it to the empty cell
        if (is_valid_in_row(row, num) && is_valid_in_column(col, num) && is_valid_in_box(row, col, num)) {
            grid[row][col] = num;

            // Recursively solve the puzzle with the new number
            if (solve_sudoku()) {
                return 1;
            }

            // If the puzzle is not solved, then reset the empty cell to 0
            grid[row][col] = 0;
        }
    }

    // If no valid number could be found for the empty cell, then the puzzle cannot be solved
    return 0;
}

int main() {
    // Print the original Sudoku puzzle
    printf("Original puzzle:\n");
    print_grid();

    // Solve the Sudoku puzzle
    int solved = solve_sudoku();

    // Print the solved Sudoku puzzle
    printf("\nSolved puzzle:\n");
    print_grid();

    return 0;
}