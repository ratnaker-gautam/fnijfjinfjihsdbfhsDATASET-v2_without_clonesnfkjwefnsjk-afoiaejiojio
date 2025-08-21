//Code Llama-13B DATASET v1.0 Category: Sudoku solver ; Style: happy
// Sudoku Solver
// Written in C

#include <stdio.h>
#include <stdlib.h>

// Function to check if a number is unique in a row
int checkRow(int board[9][9], int row, int num) {
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is unique in a column
int checkCol(int board[9][9], int col, int num) {
    for (int i = 0; i < 9; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is unique in a 3x3 sub-box
int checkBox(int board[9][9], int row, int col, int num) {
    for (int i = row; i < row + 3; i++) {
        for (int j = col; j < col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to check if a number is unique in the board
int checkUnique(int board[9][9], int row, int col, int num) {
    if (checkRow(board, row, num) && checkCol(board, col, num) && checkBox(board, row - row % 3, col - col % 3, num)) {
        return 1;
    }
    return 0;
}

// Function to solve a Sudoku puzzle
void solveSudoku(int board[9][9]) {
    int row = 0, col = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                row = i;
                col = j;
                break;
            }
        }
        if (row != 0 && col != 0) {
            break;
        }
    }
    if (row == 9 && col == 9) {
        // Puzzle is solved
        return;
    }
    for (int num = 1; num <= 9; num++) {
        if (checkUnique(board, row, col, num)) {
            board[row][col] = num;
            solveSudoku(board);
            board[row][col] = 0;
        }
    }
}

int main() {
    int board[9][9] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    };
    solveSudoku(board);
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    return 0;
}