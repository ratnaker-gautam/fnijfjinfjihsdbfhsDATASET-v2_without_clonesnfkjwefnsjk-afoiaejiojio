//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 9

// The Sudoku board
int board[BOARD_SIZE][BOARD_SIZE];

// Function to check if a number is valid in a given row
bool is_valid_in_row(int row, int num) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[row][i] == num) {
            return false;
        }
    }
    return true;
}

// Function to check if a number is valid in a given column
bool is_valid_in_column(int col, int num) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i][col] == num) {
            return false;
        }
    }
    return true;
}

// Function to check if a number is valid in a given 3x3 box
bool is_valid_in_box(int row, int col, int num) {
    int box_row = row / 3;
    int box_col = col / 3;

    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (board[i][j] == num) {
                return false;
            }
        }
    }
    return true;
}

// Function to check if a number is valid in a given cell
bool is_valid(int row, int col, int num) {
    return is_valid_in_row(row, num) && is_valid_in_column(col, num) && is_valid_in_box(row, col, num);
}

// Function to find an empty cell
bool find_empty_cell(int *row, int *col) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                *row = i;
                *col = j;
                return true;
            }
        }
    }
    return false;
}

// Function to solve the Sudoku puzzle
bool solve_sudoku() {
    int row, col;

    // Find an empty cell
    if (!find_empty_cell(&row, &col)) {
        return true;
    }

    // Try all possible numbers for the empty cell
    for (int num = 1; num <= BOARD_SIZE; num++) {
        // Check if the number is valid in the cell
        if (is_valid(row, col, num)) {
            // Set the number in the cell
            board[row][col] = num;

            // Recursively solve the puzzle
            if (solve_sudoku()) {
                return true;
            }

            // If the puzzle cannot be solved with this number, reset the cell to 0
            board[row][col] = 0;
        }
    }

    // If no valid number can be found for the empty cell, the puzzle cannot be solved
    return false;
}

// Function to print the Sudoku puzzle
void print_sudoku() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the Sudoku board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Set the initial values for the Sudoku board
    board[0][0] = 5;
    board[0][1] = 3;
    board[0][4] = 6;
    board[1][0] = 6;
    board[1][3] = 1;
    board[1][4] = 4;
    board[1][5] = 5;
    board[2][1] = 4;
    board[2][2] = 2;
    board[2][4] = 8;
    board[4][0] = 3;
    board[4][3] = 5;
    board[4][5] = 6;
    board[4][6] = 4;
    board[5][0] = 1;
    board[5][1] = 2;
    board[5][2] = 3;
    board[5][6] = 8;
    board[6][1] = 8;
    board[6][2] = 9;
    board[6][4] = 7;
    board[7][0] = 7;
    board[7][2] = 1;
    board[7][7] = 5;
    board[8][0] = 9;
    board[8][3] = 2;
    board[8][6] = 3;

    // Print the initial Sudoku board
    printf("Initial Sudoku board:\n");
    print_sudoku();

    // Solve the Sudoku puzzle
    if (solve_sudoku()) {
        // Print the solved Sudoku board
        printf("\nSolved Sudoku board:\n");
        print_sudoku();
    } else {
        printf("\nThe Sudoku puzzle cannot be solved.");
    }

    return 0;
}