//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 9
#define ROWS 9
#define COLS 9

// Define the Sudoku board
typedef struct SudokuBoard {
    int board[ROWS][COLS];
} SudokuBoard;

// Function to print the Sudoku board
void print_board(SudokuBoard* board) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%3d", board->board[i][j]);
        }
        printf("\n");
    }
}

// Function to solve the Sudoku board
void solve_sudoku(SudokuBoard* board) {
    // Check if the board is already solved
    if (is_solved(board)) {
        printf("Sudoku is already solved.\n");
        return;
    }

    // Choose an empty cell and solve it
    int row = choose_empty_row(board);
    int col = choose_empty_col(board, row);

    for (int num = 1; num <= MAX_SIZE; num++) {
        if (is_valid_number(board, row, col, num)) {
            board->board[row][col] = num;
            solve_sudoku(board);
            if (is_solved(board)) {
                printf("Sudoku is solved with %d\n", num);
                return;
            }
        }
    }
    printf("Sudoku cannot be solved\n");
}

// Function to check if a cell is empty
int is_empty(SudokuBoard* board, int row, int col) {
    return board->board[row][col] == 0;
}

// Function to check if a number is valid in a cell
int is_valid_number(SudokuBoard* board, int row, int col, int num) {
    // Check row
    for (int i = 0; i < COLS; i++) {
        if (board->board[row][i] == num) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < ROWS; i++) {
        if (board->board[i][col] == num) {
            return 0;
        }
    }

    // Check box
    int box_row = row - (row % 3);
    int box_col = col - (col % 3);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board->board[box_row + i][box_col + j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to choose an empty cell
int choose_empty_row(SudokuBoard* board) {
    for (int i = 0; i < ROWS; i++) {
        if (is_empty(board, i, 0)) {
            return i;
        }
    }
    return -1;
}

// Function to choose an empty column
int choose_empty_col(SudokuBoard* board, int row) {
    for (int j = 0; j < COLS; j++) {
        if (is_empty(board, row, j)) {
            return j;
        }
    }
    return -1;
}

// Function to check if the Sudoku board is solved
int is_solved(SudokuBoard* board) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (is_empty(board, i, j)) {
                return 0;
            }
        }
    }
    return 1;
}

// Main function
int main() {
    SudokuBoard board;

    // Initialize the Sudoku board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board.board[i][j] = 0;
        }
    }

    // Solve the Sudoku board
    solve_sudoku(&board);

    // Print the solved Sudoku board
    print_board(&board);

    return 0;
}