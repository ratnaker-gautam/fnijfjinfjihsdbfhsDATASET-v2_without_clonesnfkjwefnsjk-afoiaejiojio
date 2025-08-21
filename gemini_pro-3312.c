//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 9

// Sudoku grid
int grid[N][N];

// Print the Sudoku grid
void print_grid() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Check if a number is safe to place in a cell
int is_safe(int row, int col, int num) {
    // Check row
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < N; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }

    // Check box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }

    // Safe to place
    return 1;
}

// Find an empty cell
int find_empty_cell(int *row, int *col) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }

    // No empty cell found
    return 0;
}

// Solve the Sudoku
int solve_sudoku() {
    int row, col;

    // Find an empty cell
    if (!find_empty_cell(&row, &col)) {
        return 1;  // Sudoku is solved
    }

    // Try all possible numbers
    for (int num = 1; num <= N; num++) {
        // Check if the number is safe to place
        if (is_safe(row, col, num)) {
            // Place the number and recursively solve the rest of the Sudoku
            grid[row][col] = num;
            if (solve_sudoku()) {
                return 1;  // Sudoku is solved
            }
            // Backtrack if the recursion fails
            grid[row][col] = 0;
        }
    }

    // No solution found
    return 0;
}

int main() {
    // Initialize the Sudoku grid
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = 0;
        }
    }

    // Read the Sudoku from the user
    printf("Enter the Sudoku grid (0 for empty cells):\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    // Print the original Sudoku
    printf("Original Sudoku:\n");
    print_grid();

    // Solve the Sudoku
    if (solve_sudoku()) {
        printf("Solved Sudoku:\n");
        print_grid();
    } else {
        printf("No solution found.\n");
    }

    return 0;
}