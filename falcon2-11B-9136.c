//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

// Function to print a Sudoku board
void print_board(int board[][9], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%3d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a given cell
int is_valid(int board[][9], int n, int row, int col, int num) {
    int i, j;

    for (i = 0; i < n; i++) {
        if (board[i][col] == num) return 0; // Duplicate number in column
        for (j = 0; j < n; j++) {
            if (board[row][j] == num) return 0; // Duplicate number in row
            if (board[i][j] == num) return 0; // Duplicate number in block
        }
    }
    return 1; // Number is valid
}

// Function to solve a Sudoku board
void solve_sudoku(int board[][9], int n) {
    int row, col;
    int num;

    for (row = 0; row < n; row++) {
        for (col = 0; col < n; col++) {
            if (board[row][col] == 0) {
                for (num = 1; num <= 9; num++) {
                    if (is_valid(board, n, row, col, num)) {
                        board[row][col] = num;
                        solve_sudoku(board, n);
                        if (is_solved(board, n)) return; // Sudoku is solved
                        board[row][col] = 0; // Backtrack
                    }
                }
            }
        }
    }
}

// Function to check if a Sudoku board is solved
int is_solved(int board[][9], int n) {
    int i, j;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (board[i][j] == 0) return 0; // Board is not solved
        }
    }
    return 1; // Board is solved
}

int main() {
    int board[9][9] = {
        {6, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    printf("Initial board:\n");
    print_board(board, 9);

    solve_sudoku(board, 9);

    printf("\nFinal board:\n");
    print_board(board, 9);

    return 0;
}