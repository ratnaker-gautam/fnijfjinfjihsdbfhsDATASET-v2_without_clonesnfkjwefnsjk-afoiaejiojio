//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print a 9x9 Sudoku board
void printBoard(int board[9][9]) {
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            printf("%3d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
int isValidRow(int board[9][9], int row, int num) {
    int i;
    for (i = 0; i < 9; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a column
int isValidCol(int board[9][9], int col, int num) {
    int i;
    for (i = 0; i < 9; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a 3x3 box
int isValidBox(int board[9][9], int row, int col, int num) {
    int i, j;
    for (i = row - row % 3; i < row + 1; i++) {
        for (j = col - col % 3; j < col + 1; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve a Sudoku puzzle using backtracking
int solveSudoku(int board[9][9], int row, int col) {
    int i, j, num;
    if (row == 8) {
        printBoard(board);
        return 1;
    }
    if (col == 8) {
        return solveSudoku(board, row + 1, 0);
    }
    if (board[row][col]!= 0) {
        return solveSudoku(board, row, col + 1);
    }
    for (num = 1; num <= 9; num++) {
        if (isValidRow(board, row, num) && isValidCol(board, col, num) && isValidBox(board, row - row % 3, col - col % 3, num)) {
            board[row][col] = num;
            if (solveSudoku(board, row, col + 1)) {
                return 1;
            }
            board[row][col] = 0;
        }
    }
    return 0;
}

// Function to generate a random Sudoku puzzle
void generateSudoku(int board[9][9]) {
    int i, j, num;
    srand(time(NULL));
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
}

// Main function
int main() {
    int board[9][9];
    generateSudoku(board);
    solveSudoku(board, 0, 0);
    return 0;
}