//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

// Function to initialize the Sudoku grid with random numbers between 1 and 9
void init_grid(int grid[SIZE][SIZE]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 9 + 1;
        }
    }
}

// Function to print the Sudoku grid
void print_grid(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
int is_valid_row(int grid[SIZE][SIZE], int row, int num) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a column
int is_valid_col(int grid[SIZE][SIZE], int col, int num) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a 3x3 box
int is_valid_box(int grid[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (grid[row + i][col + j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle using backtracking
int solve_sudoku(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                grid[i][j] = 1;
                if (!solve_sudoku(grid)) {
                    grid[i][j] = 0;
                }
            }
        }
    }
    return 1;
}

int main() {
    int grid[SIZE][SIZE];
    init_grid(grid);
    print_grid(grid);
    solve_sudoku(grid);
    print_grid(grid);
    return 0;
}