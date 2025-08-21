//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_SIZE 81
#define MAX_DIMENSION 9

// Function to check if a given number can be placed at a particular position in the Sudoku board
int is_valid(int board[MAX_SIZE][MAX_DIMENSION], int row, int col, int num) {
    // Check row
    for (int i = 0; i < MAX_DIMENSION; i++) {
        if (board[row][i] == num && i!= col) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < MAX_DIMENSION; i++) {
        if (board[i][col] == num && i!= row) {
            return 0;
        }
    }

    // Check box
    int box_x = (row / MAX_DIMENSION) * MAX_DIMENSION;
    int box_y = (col / MAX_DIMENSION) * MAX_DIMENSION;

    for (int i = box_x; i < box_x + MAX_DIMENSION; i++) {
        for (int j = box_y; j < box_y + MAX_DIMENSION; j++) {
            if (board[i][j] == num && (i!= row || j!= col)) {
                return 0;
            }
        }
    }

    return 1;
}

// Function to solve the Sudoku board
void solve_sudoku(int board[MAX_SIZE][MAX_DIMENSION]) {
    int row, col;

    // Check if the board is already solved
    for (int i = 0; i < MAX_DIMENSION; i++) {
        for (int j = 0; j < MAX_DIMENSION; j++) {
            if (board[i][j] == 0) {
                return;
            }
        }
    }

    // Start with the first empty cell
    for (row = 0; row < MAX_DIMENSION; row++) {
        for (col = 0; col < MAX_DIMENSION; col++) {
            if (board[row][col] == 0) {
                for (int num = 1; num <= MAX_DIMENSION; num++) {
                    if (is_valid(board, row, col, num)) {
                        board[row][col] = num;
                        solve_sudoku(board);
                        board[row][col] = 0;
                    }
                }
            }
        }
    }
}

// Function to print the Sudoku board
void print_sudoku(int board[MAX_SIZE][MAX_DIMENSION]) {
    int i, j;

    for (i = 0; i < MAX_DIMENSION; i++) {
        for (j = 0; j < MAX_DIMENSION; j++) {
            printf("%d", board[i][j]);
            if (j == MAX_DIMENSION - 1) {
                printf("\n");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    int board[MAX_SIZE][MAX_DIMENSION] = {0};

    // Populate the Sudoku board with a partially filled puzzle
    board[0][0] = 5;
    board[0][1] = 6;
    board[0][2] = 7;
    board[0][3] = 8;
    board[0][4] = 9;
    board[0][5] = 1;
    board[0][6] = 4;
    board[0][7] = 3;
    board[0][8] = 2;

    board[1][0] = 3;
    board[1][1] = 4;
    board[1][2] = 5;
    board[1][3] = 6;
    board[1][4] = 7;
    board[1][5] = 8;
    board[1][6] = 9;
    board[1][7] = 1;
    board[1][8] = 2;

    board[2][0] = 1;
    board[2][1] = 2;
    board[2][2] = 3;
    board[2][3] = 4;
    board[2][4] = 5;
    board[2][5] = 6;
    board[2][6] = 7;
    board[2][7] = 8;
    board[2][8] = 9;

    board[3][0] = 6;
    board[3][1] = 7;
    board[3][2] = 8;
    board[3][3] = 9;
    board[3][4] = 1;
    board[3][5] = 2;
    board[3][6] = 3;
    board[3][7] = 4;
    board[3][8] = 5;

    board[4][0] = 9;
    board[4][1] = 1;
    board[4][2] = 2;
    board[4][3] = 3;
    board[4][4] = 4;
    board[4][5] = 5;
    board[4][6] = 6;
    board[4][7] = 7;
    board[4][8] = 8;

    board[5][0] = 8;
    board[5][1] = 3;
    board[5][2] = 4;
    board[5][3] = 5;
    board[5][4] = 6;
    board[5][5] = 7;
    board[5][6] = 9;
    board[5][7] = 1;
    board[5][8] = 2;

    board[6][0] = 2;
    board[6][1] = 3;
    board[6][2] = 4;
    board[6][3] = 5;
    board[6][4] = 6;
    board[6][5] = 7;
    board[6][6] = 8;
    board[6][7] = 9;
    board[6][8] = 1;

    board[7][0] = 5;
    board[7][1] = 6;
    board[7][2] = 7;
    board[7][3] = 8;
    board[7][4] = 9;
    board[7][5] = 1;
    board[7][6] = 4;
    board[7][7] = 3;
    board[7][8] = 2;

    board[8][0] = 4;
    board[8][1] = 5;
    board[8][2] = 6;
    board[8][3] = 7;
    board[8][4] = 8;
    board[8][5] = 9;
    board[8][6] = 1;
    board[8][7] = 2;
    board[8][8] = 3;

    // Solve the Sudoku board
    solve_sudoku(board);

    // Print the solved Sudoku board
    print_sudoku(board);

    return 0;
}