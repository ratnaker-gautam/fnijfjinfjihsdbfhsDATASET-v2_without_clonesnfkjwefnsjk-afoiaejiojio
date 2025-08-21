//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: funny
#include <stdio.h>
#include <stdlib.h>

// Define the sudoku grid
int grid[9][9] = {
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

// Function to print the sudoku grid
void print_grid() {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is safe to place in a cell
int is_safe(int row, int col, int num) {
    // Check if the number is already present in the row
    for (int i = 0; i < 9; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }

    // Check if the number is already present in the column
    for (int i = 0; i < 9; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }

    // Check if the number is already present in the 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the sudoku grid
int solve() {
    // Iterate over all the cells in the grid
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            // If the cell is empty, try all possible numbers
            if (grid[i][j] == 0) {
                for (int num = 1; num <= 9; num++) {
                    // Check if the number is safe to place in the cell
                    if (is_safe(i, j, num)) {
                        // Place the number in the cell and recursively solve the grid
                        grid[i][j] = num;
                        if (solve()) {
                            return 1;
                        } else {
                            // If the grid cannot be solved with this number, reset the cell to empty
                            grid[i][j] = 0;
                        }
                    }
                }
                // If none of the numbers can be placed in the cell, the grid cannot be solved
                return 0;
            }
        }
    }

    // If all the cells are filled, the grid is solved
    return 1;
}

int main() {
    // Print the original grid
    printf("Original grid:\n");
    print_grid();

    // Solve the grid
    if (solve()) {
        // Print the solved grid
        printf("Solved grid:\n");
        print_grid();
    } else {
        // The grid cannot be solved
        printf("The grid cannot be solved.\n");
    }

    return 0;
}