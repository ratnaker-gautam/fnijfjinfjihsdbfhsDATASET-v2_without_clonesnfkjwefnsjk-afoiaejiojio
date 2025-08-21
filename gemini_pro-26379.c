//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: interoperable
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

#define BOARD_SIZE 9

typedef struct {
    int value;
    bool fixed;
} cell;

typedef struct {
    cell cells[BOARD_SIZE][BOARD_SIZE];
} board;

// Initialize a new board
void init_board(board *b) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            b->cells[i][j].value = 0;
            b->cells[i][j].fixed = false;
        }
    }
}

// Print the board to the console
void print_board(board *b) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (b->cells[i][j].fixed) {
                printf("%d ", b->cells[i][j].value);
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

// Check if a move is valid
bool is_valid_move(board *b, int row, int col, int value) {
    // Check if the value is already present in the row
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (b->cells[row][i].value == value) {
            return false;
        }
    }

    // Check if the value is already present in the column
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (b->cells[i][col].value == value) {
            return false;
        }
    }

    // Check if the value is already present in the 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (b->cells[i][j].value == value) {
                return false;
            }
        }
    }

    return true;
}

// Solve the sudoku puzzle
bool solve_sudoku(board *b) {
    // Find the first empty cell
    int row, col;
    for (row = 0; row < BOARD_SIZE; row++) {
        for (col = 0; col < BOARD_SIZE; col++) {
            if (b->cells[row][col].value == 0) {
                goto found;
            }
        }
    }

found:
    // If there are no empty cells, the puzzle is solved
    if (row == BOARD_SIZE && col == BOARD_SIZE) {
        return true;
    }

    // Try all possible values for the empty cell
    for (int value = 1; value <= BOARD_SIZE; value++) {
        // Check if the value is valid
        if (is_valid_move(b, row, col, value)) {
            // Set the value in the cell
            b->cells[row][col].value = value;

            // Recursively solve the puzzle
            if (solve_sudoku(b)) {
                return true;
            }

            // If the puzzle could not be solved with this value, reset the cell
            b->cells[row][col].value = 0;
        }
    }

    // If no valid values could be found, the puzzle cannot be solved
    return false;
}

int main() {
    // Initialize the board
    board b;
    init_board(&b);

    // Set some fixed values
    b.cells[0][0].value = 5;
    b.cells[0][0].fixed = true;
    b.cells[1][1].value = 3;
    b.cells[1][1].fixed = true;
    b.cells[2][2].value = 7;
    b.cells[2][2].fixed = true;

    // Print the initial board
    printf("Initial board:\n");
    print_board(&b);

    // Solve the puzzle
    if (solve_sudoku(&b)) {
        // Print the solved board
        printf("Solved board:\n");
        print_board(&b);
    } else {
        printf("Puzzle could not be solved.\n");
    }

    return 0;
}