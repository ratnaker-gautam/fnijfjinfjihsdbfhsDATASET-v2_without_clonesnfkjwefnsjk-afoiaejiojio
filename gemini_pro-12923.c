//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

// The size of the Sudoku board.
#define BOARD_SIZE 9

// The number of cells in a Sudoku board.
#define NUM_CELLS BOARD_SIZE * BOARD_SIZE

// The number of squares in a Sudoku board.
#define NUM_SQUARES 3

// The number of cells in a Sudoku square.
#define NUM_CELLS_IN_SQUARE NUM_SQUARES * NUM_SQUARES

// The number of rows in a Sudoku board.
#define NUM_ROWS BOARD_SIZE

// The number of columns in a Sudoku board.
#define NUM_COLS BOARD_SIZE

typedef struct {
    int value;
    bool fixed;
} Cell;

typedef Cell Board[BOARD_SIZE][BOARD_SIZE];

// Checks if the given value is valid for the given cell in the given board.
bool is_valid(Board board, int row, int col, int value) {
    // Check if the value is already present in the row.
    for (int i = 0; i < NUM_COLS; i++) {
        if (board[row][i].value == value) {
            return false;
        }
    }

    // Check if the value is already present in the column.
    for (int i = 0; i < NUM_ROWS; i++) {
        if (board[i][col].value == value) {
            return false;
        }
    }

    // Check if the value is already present in the square.
    int square_row = row / NUM_SQUARES;
    int square_col = col / NUM_SQUARES;

    for (int i = 0; i < NUM_CELLS_IN_SQUARE; i++) {
        int cell_row = square_row * NUM_SQUARES + i / NUM_SQUARES;
        int cell_col = square_col * NUM_SQUARES + i % NUM_SQUARES;

        if (board[cell_row][cell_col].value == value) {
            return false;
        }
    }

    return true;
}

// Solves the given Sudoku board.
bool solve(Board board) {
    // Find the first empty cell.
    int row, col;
    for (row = 0; row < NUM_ROWS; row++) {
        for (col = 0; col < NUM_COLS; col++) {
            if (board[row][col].value == 0) {
                goto found;
            }
        }
    }

    // No empty cells found, the board is solved.
    return true;

found:
    // Try all possible values for the empty cell.
    for (int value = 1; value <= NUM_CELLS; value++) {
        // Check if the value is valid for the given cell.
        if (is_valid(board, row, col, value)) {
            // Set the value of the empty cell.
            board[row][col].value = value;

            // Recursively solve the remaining board.
            if (solve(board)) {
                return true;
            }

            // The recursive call failed, reset the value of the empty cell.
            board[row][col].value = 0;
        }
    }

    // No valid value was found for the empty cell, the board is unsolvable.
    return false;
}

// Prints the given Sudoku board.
void print_board(Board board) {
    for (int row = 0; row < NUM_ROWS; row++) {
        for (int col = 0; col < NUM_COLS; col++) {
            printf("%d ", board[row][col].value);
        }
        printf("\n");
    }
}

int main() {
    // Create a Sudoku board.
    Board board = {
        {{8, true}, {5, true}, {0, false}, {0, false}, {0, false}, {2, true}, {4, true}, {0, false}, {0, false}},
        {{7, true}, {2, true}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}},
        {{0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}, {0, false}}
    };

    // Solve the Sudoku board.
    if (solve(board)) {
        // The board was solved successfully.
        print_board(board);
    } else {
        // The board could not be solved.
        printf("The board is unsolvable.\n");
    }

    return 0;
}