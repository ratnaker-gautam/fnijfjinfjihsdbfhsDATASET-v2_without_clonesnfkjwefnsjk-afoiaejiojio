//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_ATTEMPTS 1000

// Function to initialize the Sudoku board
void init_board(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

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
int is_valid_col(int board[MAX_SIZE][MAX_SIZE], int col, int num) {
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
    int box_row = (row / 3) * 3;
    int box_col = (col / 3) * 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle
int solve_sudoku(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j, num = 1;
    while (num <= 9) {
        int row = rand() % MAX_SIZE;
        int col = rand() % MAX_SIZE;
        if (board[row][col] == 0 && is_valid_row(board, row, num) && is_valid_col(board, col, num) && is_valid_box(board, row, col, num)) {
            board[row][col] = num;
            if (solve_sudoku(board)) {
                return 1;
            } else {
                board[row][col] = 0;
            }
        }
        num++;
    }
    return 0;
}

// Main function
int main() {
    srand(time(NULL));
    int board[MAX_SIZE][MAX_SIZE];
    init_board(board);
    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        attempts++;
        print_board(board);
        if (solve_sudoku(board)) {
            printf("Solution found!\n");
            break;
        } else {
            printf("No solution found.\n");
        }
        init_board(board);
    }
    return 0;
}