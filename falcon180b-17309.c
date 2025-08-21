//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 9
#define MAX_VALUE 9

// Function to initialize the Sudoku board with random values
void initBoard(int board[SIZE][SIZE]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % MAX_VALUE;
        }
    }
}

// Function to print the Sudoku board
void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a value is valid in a row
int checkRow(int board[SIZE][SIZE], int row, int value) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == value) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a value is valid in a column
int checkCol(int board[SIZE][SIZE], int col, int value) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[i][col] == value) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a value is valid in a 3x3 box
int checkBox(int board[SIZE][SIZE], int row, int col, int value) {
    int i, j;
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (i = boxRow; i < boxRow + 3; i++) {
        for (j = boxCol; j < boxCol + 3; j++) {
            if (board[i][j] == value) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku board using backtracking
void solveSudoku(int board[SIZE][SIZE], int row, int col) {
    int i, j;
    if (row == SIZE - 1 && col == SIZE - 1) {
        printBoard(board);
        return;
    }
    if (col == SIZE - 1) {
        row++;
        col = 0;
    }
    if (checkRow(board, row, board[row][col]) == 0 || checkCol(board, col, board[row][col]) == 0 || checkBox(board, row, col, board[row][col]) == 0) {
        board[row][col] = 0;
        solveSudoku(board, row, col + 1);
    } else {
        board[row][col] = board[row][col] + 1;
        solveSudoku(board, row, col + 1);
    }
}

// Function to run the Sudoku solver
int main() {
    int board[SIZE][SIZE];
    initBoard(board);
    solveSudoku(board, 0, 0);
    return 0;
}