//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to check if a given value can be placed in a specific cell of the Sudoku board
bool isSafe(int board[9][9], int row, int col, int num) {
    // Check if the number is already present in the row
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == num) {
            return false;
        }
    }

    // Check if the number is already present in the column
    for (int i = 0; i < 9; i++) {
        if (board[i][col] == num) {
            return false;
        }
    }

    // Check if the number is already present in the 3x3 box
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[boxRow + i][boxCol + j] == num) {
                return false;
            }
        }
    }

    return true;
}

// Function to solve the Sudoku board using backtracking
bool solveSudoku(int board[9][9]) {
    // Check if the board is already solved
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                return false;
            }
        }
    }

    // Find an empty cell in the board
    int row, col;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (board[row][col] == 0) {
                break;
            }
        }
        if (col == 9) {
            break;
        }
    }

    // If no empty cell is found, the board is solved
    if (row == 9 && col == 9) {
        return true;
    }

    // Try to place numbers from 1 to 9 in the empty cell
    for (int num = 1; num <= 9; num++) {
        if (isSafe(board, row, col, num)) {
            // Place the number in the empty cell
            board[row][col] = num;

            // Recursively solve the board if a solution is found
            if (solveSudoku(board)) {
                return true;
            }

            // If no solution is found, backtrack and try with another number
            board[row][col] = 0;
        }
    }

    // If no solution is found, the board cannot be solved
    return false;
}

int main() {
    int board[9][9] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    if (solveSudoku(board)) {
        printf("Sudoku solved!\n");
    } else {
        printf("Sudoku unsolved.\n");
    }

    return 0;
}