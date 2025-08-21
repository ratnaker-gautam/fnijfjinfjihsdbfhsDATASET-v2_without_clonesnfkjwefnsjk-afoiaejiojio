//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 9
#define EMPTY_CELL 0

// Define the Sudoku board as a 2D array
int board[BOARD_SIZE][BOARD_SIZE];

// Function to check if a number is safe to place in a given cell
bool is_safe(int row, int col, int num) {
    // Check row and column for the number
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return false;
        }
    }

    // Check the 3x3 subgrid for the number
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (board[i][j] == num) {
                return false;
            }
        }
    }

    // If all checks pass, the number is safe to place
    return true;
}

// Recursive function to solve the Sudoku puzzle
bool solve_sudoku(int row, int col) {
    // If we have reached the end of the board, the puzzle is solved
    if (row == BOARD_SIZE) {
        return true;
    }

    // If the current cell is empty, try filling it with a valid number
    if (board[row][col] == EMPTY_CELL) {
        for (int num = 1; num <= BOARD_SIZE; num++) {
            if (is_safe(row, col, num)) {
                board[row][col] = num;

                // Recursively solve the puzzle with the updated board
                if (solve_sudoku(row + (col + 1) / BOARD_SIZE, (col + 1) % BOARD_SIZE)) {
                    return true;
                }

                // If the recursive call fails, reset the cell to empty
                board[row][col] = EMPTY_CELL;
            }
        }
    }

    // If no valid number can be placed in the current cell, the puzzle cannot be solved
    return false;
}

// Function to print the Sudoku board
void print_board() {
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

    // Read the input Sudoku puzzle
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            scanf("%d", &board[i][j]);
        }
    }

    // Solve the Sudoku puzzle
    bool solved = solve_sudoku(0, 0);

    // Print the solved Sudoku puzzle
    if (solved) {
        print_board();
    } else {
        printf("The puzzle cannot be solved.\n");
    }

    return 0;
}