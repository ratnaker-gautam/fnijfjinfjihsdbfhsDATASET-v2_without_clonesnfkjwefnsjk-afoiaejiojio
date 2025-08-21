//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define BOARD_SIZE (SIZE * SIZE)

// Function prototypes
void print_board(int board[BOARD_SIZE]);
int is_valid_move(int board[BOARD_SIZE], int row, int col, int value);
int find_empty_cell(int board[BOARD_SIZE]);
int solve_sudoku(int board[BOARD_SIZE]);

int main() {
    int board[BOARD_SIZE];
    int i, j, value;

    // Initialize the board with random values
    srand(time(NULL));
    for (i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 9 + 1;
    }

    // Print the initial board
    printf("Initial board:\n");
    print_board(board);

    // Solve the Sudoku puzzle
    if (solve_sudoku(board)) {
        printf("Solution found:\n");
        print_board(board);
    } else {
        printf("No solution found.\n");
    }

    return 0;
}

void print_board(int board[BOARD_SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i * SIZE + j]);
        }
        printf("\n");
    }
}

int is_valid_move(int board[BOARD_SIZE], int row, int col, int value) {
    int i, j;

    // Check row
    for (i = 0; i < SIZE; i++) {
        if (board[row * SIZE + i] == value) {
            return 0;
        }
    }

    // Check column
    for (i = 0; i < SIZE; i++) {
        if (board[i * SIZE + col] == value) {
            return 0;
        }
    }

    // Check 3x3 box
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[(row / SIZE) * SIZE + i * SIZE + j] == value) {
                return 0;
            }
        }
    }

    return 1;
}

int find_empty_cell(int board[BOARD_SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i * SIZE + j] == 0) {
                return i * SIZE + j;
            }
        }
    }

    return -1;
}

int solve_sudoku(int board[BOARD_SIZE]) {
    int empty_cell, value;

    while ((empty_cell = find_empty_cell(board))!= -1) {
        for (value = 1; value <= 9; value++) {
            if (is_valid_move(board, empty_cell / SIZE, empty_cell % SIZE, value)) {
                board[empty_cell] = value;

                if (solve_sudoku(board)) {
                    return 1;
                }

                board[empty_cell] = 0;
            }
        }

        return 0;
    }

    return 1;
}