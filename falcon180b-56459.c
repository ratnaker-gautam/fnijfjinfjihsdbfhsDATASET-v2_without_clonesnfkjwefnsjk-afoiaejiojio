//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 9

// Function to print the Sudoku grid
void print_grid(int grid[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for(i=0; i<MAX_SIZE; i++) {
        for(j=0; j<MAX_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
int is_valid_row(int grid[MAX_SIZE][MAX_SIZE], int row, int num) {
    int i;
    for(i=0; i<MAX_SIZE; i++) {
        if(grid[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a column
int is_valid_col(int grid[MAX_SIZE][MAX_SIZE], int col, int num) {
    int i;
    for(i=0; i<MAX_SIZE; i++) {
        if(grid[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a box
int is_valid_box(int grid[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int i, j;
    for(i=row; i<row+3; i++) {
        for(j=col; j<col+3; j++) {
            if(grid[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle
int solve_sudoku(int grid[MAX_SIZE][MAX_SIZE]) {
    int i, j, k;
    for(i=0; i<MAX_SIZE; i++) {
        for(j=0; j<MAX_SIZE; j++) {
            if(grid[i][j] == 0) {
                for(k=1; k<=MAX_SIZE; k++) {
                    if(is_valid_row(grid, i, k) && is_valid_col(grid, j, k) && is_valid_box(grid, i-i%3, j-j%3, k)) {
                        grid[i][j] = k;
                        if(solve_sudoku(grid)) {
                            return 1;
                        } else {
                            grid[i][j] = 0;
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

// Main function
int main() {
    int grid[MAX_SIZE][MAX_SIZE];
    int i, j;

    // Initialize the Sudoku grid with zeros
    for(i=0; i<MAX_SIZE; i++) {
        for(j=0; j<MAX_SIZE; j++) {
            grid[i][j] = 0;
        }
    }

    // Get user input for the Sudoku puzzle
    printf("Enter the Sudoku puzzle (0 for empty cells):\n");
    for(i=0; i<MAX_SIZE; i++) {
        for(j=0; j<MAX_SIZE; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    // Solve the Sudoku puzzle
    if(solve_sudoku(grid)) {
        printf("Solved Sudoku puzzle:\n");
        print_grid(grid);
    } else {
        printf("Sorry, the Sudoku puzzle is unsolvable.\n");
    }

    return 0;
}