//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

int main() {
    int board[9][9];

    // Initialize board with random values
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board[i][j] = rand() % 10 + 1;
        }
    }

    // Print the initial board
    printf("Initial Board:\n");
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Solve the board
    solve_sudoku(board);

    // Print the solved board
    printf("\nSolved Board:\n");
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}

// Solve the Sudoku board using backtracking
int solve_sudoku(int board[9][9]) {
    // Check if board is already solved
    if (is_solved(board)) {
        return 1;
    }

    // Try each empty cell
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                // Try each number from 1 to 9
                for (int num = 1; num <= 9; num++) {
                    if (is_valid(board, i, j, num)) {
                        // Set the number in the cell
                        board[i][j] = num;

                        // Recursively solve the board
                        if (solve_sudoku(board)) {
                            return 1;
                        }

                        // If the board is solved, we found a solution
                        if (is_solved(board)) {
                            return 1;
                        }

                        // If the number doesn't work, backtrack and try another number
                        board[i][j] = 0;
                    }
                }
            }
        }
    }

    return 0;
}

// Check if a cell is empty
int is_empty(int board[9][9], int row, int col) {
    return board[row][col] == 0;
}

// Check if a cell is valid
int is_valid(int board[9][9], int row, int col, int num) {
    // Check row
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == num && row!= i) {
            return 0;
        }
    }

    // Check column
    for (int j = 0; j < 9; j++) {
        if (board[j][col] == num && col!= j) {
            return 0;
        }
    }

    // Check 3x3 box
    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (int i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num && (i!= row || j!= col)) {
                return 0;
            }
        }
    }

    return 1;
}

// Check if the board is solved
int is_solved(int board[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (is_empty(board, i, j)) {
                return 0;
            }
        }
    }

    return 1;
}