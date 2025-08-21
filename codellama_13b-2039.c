//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_SUDOKU_SIZE 9

// Sudoku board
int board[MAX_SUDOKU_SIZE][MAX_SUDOKU_SIZE];

// Sudoku puzzle
int puzzle[MAX_SUDOKU_SIZE][MAX_SUDOKU_SIZE] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

// Function to check if a number is already used in a row
int is_row_used(int row, int num) {
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        if (board[row][i] == num) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a number is already used in a column
int is_col_used(int col, int num) {
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        if (board[i][col] == num) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a number is already used in a 3x3 square
int is_square_used(int row, int col, int num) {
    int square_row = row - (row % 3);
    int square_col = col - (col % 3);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[square_row + i][square_col + j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to solve the Sudoku puzzle
void solve_sudoku(int row, int col) {
    // Base case: If the current position is empty, fill it with the first number that is not used
    if (board[row][col] == 0) {
        for (int i = 1; i <= MAX_SUDOKU_SIZE; i++) {
            if (!is_row_used(row, i) && !is_col_used(col, i) && !is_square_used(row, col, i)) {
                board[row][col] = i;
                break;
            }
        }
    }

    // Recursive case: If the current position is not empty, try the next position
    if (board[row][col] != 0) {
        if (col == MAX_SUDOKU_SIZE - 1) {
            solve_sudoku(row + 1, 0);
        } else {
            solve_sudoku(row, col + 1);
        }
    }
}

int main() {
    // Initialize the Sudoku board
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        for (int j = 0; j < MAX_SUDOKU_SIZE; j++) {
            board[i][j] = puzzle[i][j];
        }
    }

    // Solve the Sudoku puzzle
    solve_sudoku(0, 0);

    // Print the solved Sudoku board
    for (int i = 0; i < MAX_SUDOKU_SIZE; i++) {
        for (int j = 0; j < MAX_SUDOKU_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}