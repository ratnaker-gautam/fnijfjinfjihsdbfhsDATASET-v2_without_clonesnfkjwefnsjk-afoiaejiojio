//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Function to print the sudoku matrix
void print_matrix(int matrix[9][9]) {
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
bool is_valid_row(int matrix[9][9], int row, int num) {
    int i;
    for (i = 0; i < 9; i++) {
        if (matrix[row][i] == num) {
            return false;
        }
    }
    return true;
}

// Function to check if a number is valid in a column
bool is_valid_col(int matrix[9][9], int col, int num) {
    int i;
    for (i = 0; i < 9; i++) {
        if (matrix[i][col] == num) {
            return false;
        }
    }
    return true;
}

// Function to check if a number is valid in a 3x3 box
bool is_valid_box(int matrix[9][9], int row, int col, int num) {
    int i, j;
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (matrix[i][j] == num) {
                return false;
            }
        }
    }
    return true;
}

// Function to solve the sudoku matrix
bool solve_sudoku(int matrix[9][9]) {
    int i, j;
    int empty_row, empty_col;

    // Find the first empty cell
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (matrix[i][j] == 0) {
                empty_row = i;
                empty_col = j;
                break;
            }
        }
    }

    // Fill in the empty cell with a valid number
    int num = 1;
    while (!is_valid_row(matrix, empty_row, num) ||!is_valid_col(matrix, empty_col, num) ||!is_valid_box(matrix, empty_row, empty_col, num)) {
        num++;
    }
    matrix[empty_row][empty_col] = num;

    // Recursively solve the rest of the matrix
    if (solve_sudoku(matrix)) {
        return true;
    } else {
        // Backtrack if no valid number is found
        matrix[empty_row][empty_col] = 0;
        return false;
    }
}

// Function to generate a random sudoku matrix
void generate_sudoku(int matrix[9][9]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            matrix[i][j] = rand() % 9 + 1;
        }
    }
}

// Main function
int main() {
    int matrix[9][9];
    generate_sudoku(matrix);
    print_matrix(matrix);
    solve_sudoku(matrix);
    print_matrix(matrix);
    return 0;
}