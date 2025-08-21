//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define BOARD_SIZE (SIZE * SIZE)

// Function to initialize the board with random numbers
void init_board(int board[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 9 + 1;
    }
}

// Function to print the board
void print_board(int board[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", board[i]);
    }
    printf("\n");
}

// Function to check if the board is valid
int is_valid(int board[BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i] < 1 || board[i] > 9) {
            return 0;
        }
    }
    return 1;
}

// Function to check if the row is valid
int is_row_valid(int board[BOARD_SIZE], int row) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[row * BOARD_SIZE + i] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to check if the column is valid
int is_column_valid(int board[BOARD_SIZE], int column) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[i * BOARD_SIZE + column] == 0) {
            return 0;
        }
    }
    return 1;
}

// Function to check if the box is valid
int is_box_valid(int board[BOARD_SIZE], int row, int column) {
    int box_row = row - row % 3;
    int box_column = column - column % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[box_row * BOARD_SIZE + box_column + j * 3 + i] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle
void solve_sudoku(int board[BOARD_SIZE]) {
    int row, column;
    while (!is_valid(board)) {
        row = rand() % 9;
        column = rand() % 9;
        if (board[row * BOARD_SIZE + column] == 0) {
            for (int i = 1; i <= 9; i++) {
                if (is_row_valid(board, row) && is_column_valid(board, column) && is_box_valid(board, row, column)) {
                    board[row * BOARD_SIZE + column] = i;
                    break;
                }
            }
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    int board[BOARD_SIZE];
    init_board(board);
    print_board(board);
    solve_sudoku(board);
    print_board(board);
    return 0;
}