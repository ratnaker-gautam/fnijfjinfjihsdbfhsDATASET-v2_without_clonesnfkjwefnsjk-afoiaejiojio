//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to print the Sudoku board
void print_board(int board[9][9]) {
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
bool is_valid_row(int board[9][9], int row, int num) {
    int i;
    for (i = 0; i < 9; i++) {
        if (board[row][i] == num) {
            return false;
        }
    }
    return true;
}

// Function to check if a number is valid in a column
bool is_valid_column(int board[9][9], int col, int num) {
    int i;
    for (i = 0; i < 9; i++) {
        if (board[i][col] == num) {
            return false;
        }
    }
    return true;
}

// Function to check if a number is valid in a 3x3 box
bool is_valid_box(int board[9][9], int row, int col, int num) {
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[row + i][col + j] == num) {
                return false;
            }
        }
    }
    return true;
}

// Function to solve the Sudoku board
bool solve_board(int board[9][9]) {
    int i, j;
    bool solved = false;

    // Check each empty cell
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                // Try each number from 1 to 9
                for (int num = 1; num <= 9; num++) {
                    if (is_valid_row(board, i, num) && is_valid_column(board, j, num) && is_valid_box(board, i - i % 3, j - j % 3, num)) {
                        board[i][j] = num;
                        if (solve_board(board)) {
                            return true;
                        } else {
                            board[i][j] = 0;
                        }
                    }
                }
                return false;
            }
        }
    }
    return true;
}

// Main function
int main() {
    int board[9][9];

    // Initialize the board with zeros
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j] = 0;
        }
    }

    // Solve the Sudoku board
    solve_board(board);

    // Print the solved Sudoku board
    print_board(board);

    return 0;
}