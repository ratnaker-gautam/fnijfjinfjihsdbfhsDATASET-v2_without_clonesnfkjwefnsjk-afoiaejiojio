//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define MAX_VALUE 9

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

// Function to check if a value is valid in a row
int check_row(int grid[SIZE][SIZE], int row, int col, int value) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (grid[row][i] == value)
            return 0;
    }
    return 1;
}

// Function to check if a value is valid in a column
int check_col(int grid[SIZE][SIZE], int row, int col, int value) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (grid[i][col] == value)
            return 0;
    }
    return 1;
}

// Function to check if a value is valid in a 3x3 box
int check_box(int grid[SIZE][SIZE], int row, int col, int value) {
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    int i, j;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (grid[i][j] == value)
                return 0;
        }
    }
    return 1;
}

// Function to check if a value is valid in the Sudoku grid
int check_value(int grid[SIZE][SIZE], int row, int col, int value) {
    return check_row(grid, row, col, value) && check_col(grid, row, col, value) && check_box(grid, row, col, value);
}

// Function to solve the Sudoku grid
void solve_sudoku(int grid[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) {
                int value = 1;
                while (!check_value(grid, i, j, value)) {
                    value++;
                }
                grid[i][j] = value;
            }
        }
    }
}

// Function to generate a random Sudoku grid
void generate_sudoku(int grid[SIZE][SIZE]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % MAX_VALUE + 1;
        }
    }
}

// Function to print the Sudoku solution
void print_solution(int grid[SIZE][SIZE]) {
    printf("Solution:\n");
    print_grid(grid);
}

int main() {
    int grid[SIZE][SIZE];
    generate_sudoku(grid);
    solve_sudoku(grid);
    print_solution(grid);
    return 0;
}