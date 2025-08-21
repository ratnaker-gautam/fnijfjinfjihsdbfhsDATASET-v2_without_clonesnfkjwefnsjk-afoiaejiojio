//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 9
#define COLS 9
#define MAX_VALUE 9

// Define the Sudoku grid
int grid[ROWS][COLS];

// Function to initialize the Sudoku grid with random numbers
void init_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % MAX_VALUE;
        }
    }
}

// Function to print the Sudoku grid
void print_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
int is_valid_row(int row, int num) {
    int i;
    for (i = 0; i < COLS; i++) {
        if (grid[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a column
int is_valid_col(int col, int num) {
    int i;
    for (i = 0; i < ROWS; i++) {
        if (grid[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a 3x3 box
int is_valid_box(int row, int col, int num) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (grid[row - i][col - j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle
int solve_sudoku() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to fill in the Sudoku grid with valid numbers
void fill_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 0) {
                int num = rand() % MAX_VALUE;
                while (!is_valid_row(i, num) ||!is_valid_col(j, num) ||!is_valid_box(i - i % 3, j - j % 3, num)) {
                    num = rand() % MAX_VALUE;
                }
                grid[i][j] = num;
            }
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    init_grid();
    fill_grid();
    print_grid();
    if (solve_sudoku()) {
        printf("Congratulations! You solved the Sudoku puzzle!\n");
    } else {
        printf("Sorry, the Sudoku puzzle is unsolvable.\n");
    }
    return 0;
}