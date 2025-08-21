//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 9

// Function to initialize the board with zeros
void initBoard(int board[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to print the board
void printBoard(int board[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
int isValidRow(int board[N][N], int row, int num) {
    int i, j;
    for (i = 0; i < N; i++) {
        if (board[row][i] == num)
            return 0;
    }
    return 1;
}

// Function to check if a number is valid in a column
int isValidCol(int board[N][N], int col, int num) {
    int i, j;
    for (i = 0; i < N; i++) {
        if (board[i][col] == num)
            return 0;
    }
    return 1;
}

// Function to check if a number is valid in a box
int isValidBox(int board[N][N], int row, int col, int num) {
    int i, j;
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (i = boxRow; i < boxRow + 3; i++) {
        for (j = boxCol; j < boxCol + 3; j++) {
            if (board[i][j] == num)
                return 0;
        }
    }
    return 1;
}

// Function to fill the board with random numbers
void fillBoard(int board[N][N]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
}

// Function to solve the Sudoku puzzle
int solveSudoku(int board[N][N]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (isValidRow(board, i, num) && isValidCol(board, j, num) && isValidBox(board, i, j, num)) {
                        board[i][j] = num;
                        if (solveSudoku(board))
                            return 1;
                        else
                            board[i][j] = 0;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

// Main function to run the program
int main() {
    int board[N][N];
    initBoard(board);
    fillBoard(board);
    printf("Before solving:\n");
    printBoard(board);
    if (solveSudoku(board)) {
        printf("\nAfter solving:\n");
        printBoard(board);
    } else {
        printf("\nCould not solve the Sudoku puzzle.\n");
    }
    return 0;
}