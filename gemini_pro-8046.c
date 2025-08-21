//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// The size of the Sudoku board
#define SIZE 9

// A structure to represent a Sudoku cell
typedef struct {
    int value;
    bool fixed;
} Cell;

// A structure to represent the Sudoku board
typedef struct {
    Cell cells[SIZE][SIZE];
} Board;

// A function to initialize the Sudoku board
void init_board(Board *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->cells[i][j].value = 0;
            board->cells[i][j].fixed = false;
        }
    }
}

// A function to print the Sudoku board
void print_board(Board *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board->cells[i][j].value);
        }
        printf("\n");
    }
}

// A function to check if a cell is valid
bool is_valid(Board *board, int row, int col, int value) {
    // Check if the value is already present in the row
    for (int i = 0; i < SIZE; i++) {
        if (board->cells[row][i].value == value) {
            return false;
        }
    }

    // Check if the value is already present in the column
    for (int i = 0; i < SIZE; i++) {
        if (board->cells[i][col].value == value) {
            return false;
        }
    }

    // Check if the value is already present in the 3x3 box
    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (board->cells[i][j].value == value) {
                return false;
            }
        }
    }

    // The value is valid
    return true;
}

// A function to solve the Sudoku board
bool solve_board(Board *board) {
    // Find the first empty cell
    int row = -1;
    int col = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board->cells[i][j].value == 0) {
                row = i;
                col = j;
                break;
            }
        }
    }

    // If there are no empty cells, the board is solved
    if (row == -1) {
        return true;
    }

    // Try all possible values for the empty cell
    for (int value = 1; value <= SIZE; value++) {
        // Check if the value is valid
        if (is_valid(board, row, col, value)) {
            // Set the value of the empty cell
            board->cells[row][col].value = value;

            // Recursively solve the board
            if (solve_board(board)) {
                return true;
            }

            // If the recursive call fails, reset the value of the empty cell
            board->cells[row][col].value = 0;
        }
    }

    // The board cannot be solved
    return false;
}

// A function to test the Sudoku solver
int main() {
    // Create a Sudoku board
    Board board;
    init_board(&board);

    // Set some fixed values
    board.cells[0][0].value = 5;
    board.cells[0][0].fixed = true;
    board.cells[0][1].value = 3;
    board.cells[0][1].fixed = true;
    board.cells[0][2].value = 4;
    board.cells[0][2].fixed = true;
    board.cells[1][0].value = 6;
    board.cells[1][0].fixed = true;
    board.cells[1][1].value = 7;
    board.cells[1][1].fixed = true;
    board.cells[1][2].value = 8;
    board.cells[1][2].fixed = true;
    board.cells[2][0].value = 9;
    board.cells[2][0].fixed = true;
    board.cells[2][1].value = 1;
    board.cells[2][1].fixed = true;
    board.cells[2][2].value = 2;
    board.cells[2][2].fixed = true;

    // Print the unsolved board
    printf("Unsolved board:\n");
    print_board(&board);

    // Solve the board
    if (solve_board(&board)) {
        // Print the solved board
        printf("Solved board:\n");
        print_board(&board);
    } else {
        printf("The board cannot be solved.\n");
    }

    return 0;
}