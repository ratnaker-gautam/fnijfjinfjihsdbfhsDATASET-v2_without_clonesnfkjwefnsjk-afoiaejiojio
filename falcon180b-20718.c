//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_ATTEMPTS 1000

// Function to check if a number is valid in a given row
int is_valid_row(int grid[MAX_SIZE][MAX_SIZE], int row, int num) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a given column
int is_valid_column(int grid[MAX_SIZE][MAX_SIZE], int col, int num) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a given 3x3 box
int is_valid_box(int grid[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (int i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku puzzle
void solve_sudoku(int grid[MAX_SIZE][MAX_SIZE]) {
    int row, col;

    // Find the first empty cell
    for (row = 0; row < MAX_SIZE; row++) {
        for (col = 0; col < MAX_SIZE; col++) {
            if (grid[row][col] == 0) {
                break;
            }
        }
    }

    // Fill in the rest of the puzzle
    while (1) {
        int num = 1;
        while (!is_valid_row(grid, row, num) ||!is_valid_column(grid, col, num) ||!is_valid_box(grid, row, col, num)) {
            num++;
        }

        grid[row][col] = num;

        if (col == MAX_SIZE - 1) {
            col = 0;
            row++;
        } else {
            col++;
        }

        if (row == MAX_SIZE) {
            break;
        }
    }
}

// Function to print the Sudoku puzzle
void print_sudoku(int grid[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    int grid[MAX_SIZE][MAX_SIZE] = {0};

    // Initialize the grid with random numbers
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            grid[i][j] = rand() % 9 + 1;
        }
    }

    // Print the initial grid
    printf("Initial grid:\n");
    print_sudoku(grid);

    // Solve the Sudoku puzzle
    solve_sudoku(grid);

    // Print the solved grid
    printf("\nSolved grid:\n");
    print_sudoku(grid);

    return 0;
}