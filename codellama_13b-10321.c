//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: medieval
// Medieval Sudoku Solver in C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 9 // number of rows and columns in the grid

// Function to generate a random Sudoku puzzle
void generate_sudoku(int grid[N][N]) {
    // Initialize the grid with random numbers
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grid[i][j] = rand() % 9 + 1;
        }
    }
    // Make sure the puzzle is solvable by removing some numbers
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int num = grid[i][j];
            int row = i;
            int col = j;
            while (row < N && grid[row][col] == num) {
                row++;
            }
            if (row == N) {
                grid[i][j] = 0;
            }
        }
    }
}

// Function to print the Sudoku puzzle
void print_sudoku(int grid[N][N]) {
    printf("  1 2 3 4 5 6 7 8 9\n");
    for (int i = 0; i < N; i++) {
        printf("%d", i + 1);
        for (int j = 0; j < N; j++) {
            if (grid[i][j] == 0) {
                printf(" .");
            } else {
                printf(" %d", grid[i][j]);
            }
        }
        printf("\n");
    }
}

// Function to check if a number is present in a row, column, or 3x3 subgrid
int check_number(int grid[N][N], int row, int col, int num) {
    // Check if the number is already present in the row
    for (int i = 0; i < N; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }
    // Check if the number is already present in the column
    for (int i = 0; i < N; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }
    // Check if the number is already present in the 3x3 subgrid
    int row_start = (row / 3) * 3;
    int col_start = (col / 3) * 3;
    for (int i = row_start; i < row_start + 3; i++) {
        for (int j = col_start; j < col_start + 3; j++) {
            if (grid[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle
void solve_sudoku(int grid[N][N]) {
    // Find the first empty cell
    int row, col;
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (grid[row][col] == 0) {
                break;
            }
        }
        if (col == N) {
            return;
        }
    }
    // Try all numbers from 1 to 9 in the current cell
    for (int num = 1; num <= 9; num++) {
        if (check_number(grid, row, col, num)) {
            grid[row][col] = num;
            solve_sudoku(grid);
            if (grid[N - 1][N - 1] != 0) {
                return;
            }
        }
    }
    // If no number can be placed, backtrack
    grid[row][col] = 0;
}

int main() {
    int grid[N][N];
    generate_sudoku(grid);
    print_sudoku(grid);
    solve_sudoku(grid);
    print_sudoku(grid);
    return 0;
}