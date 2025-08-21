//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9

// Function to print the Sudoku board
void print_board(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
int is_valid_row(int board[MAX_SIZE][MAX_SIZE], int row, int num) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a column
int is_valid_column(int board[MAX_SIZE][MAX_SIZE], int col, int num) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a 3x3 box
int is_valid_box(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int i, j;
    for (i = row - row % 3; i < row + row % 3; i++) {
        for (j = col - col % 3; j < col + col % 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku board
int solve_sudoku(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j, k;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                for (k = 1; k <= MAX_SIZE; k++) {
                    if (is_valid_row(board, i, k) && is_valid_column(board, j, k) && is_valid_box(board, i - i % 3, j - j % 3, k)) {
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
void generate_board(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = rand() % MAX_SIZE + 1;
        }
    }
}

int main() {
    int board[MAX_SIZE][MAX_SIZE];
    generate_board(board);
    printf("Initial board:\n");
    print_board(board);
    if (solve_sudoku(board)) {
        printf("\nSolved board:\n");
        print_board(board);
    } else {
        printf("\nBoard could not be solved.\n");
    }
    return 0;
}