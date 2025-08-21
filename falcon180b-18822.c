//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define MAX_VALUE 9
#define MAX_TRIES 1000

// Function to initialize the Sudoku board
void init_board(int board[SIZE][SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to print the Sudoku board
void print_board(int board[SIZE][SIZE]) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a value is valid for a given cell
int is_valid(int board[SIZE][SIZE], int row, int col, int value) {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == value) {
            return 0;
        }
    }

    for (i = 0; i < SIZE; i++) {
        if (board[i][col] == value) {
            return 0;
        }
    }

    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == value) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku board
int solve_sudoku(int board[SIZE][SIZE]) {
    int i, j, k;
    int value = 1;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                for (k = 1; k <= MAX_VALUE; k++) {
                    if (is_valid(board, i, j, k)) {
                        board[i][j] = k;
                        if (solve_sudoku(board)) {
                            return 1;
                        } else {
                            board[i][j] = 0;
                        }
                    }
                }
                return 0;
            }
        }
    }

    return 1;
}

// Function to generate a random Sudoku board
void generate_board(int board[SIZE][SIZE]) {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % MAX_VALUE + 1;
        }
    }
}

// Function to solve a Sudoku board using a brute-force algorithm
int main() {
    int board[SIZE][SIZE];
    int tries = 0;

    init_board(board);
    generate_board(board);

    while (tries < MAX_TRIES) {
        if (solve_sudoku(board)) {
            print_board(board);
            printf("Solved in %d tries\n", tries);
            return 0;
        } else {
            tries++;
        }
    }

    printf("Could not solve the Sudoku board\n");

    return 0;
}