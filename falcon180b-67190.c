//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define N 9
#define M 9

// Function to initialize the Sudoku board
void initBoard(int board[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to check if a number is valid in a row
bool isValidRow(int board[N][M], int row, int num) {
    int i;
    for (i = 0; i < M; i++) {
        if (board[row][i] == num) {
            return false;
        }
    }
    return true;
}

// Function to check if a number is valid in a column
bool isValidCol(int board[N][M], int col, int num) {
    int i;
    for (i = 0; i < N; i++) {
        if (board[i][col] == num) {
            return false;
        }
    }
    return true;
}

// Function to check if a number is valid in a 3x3 box
bool isValidBox(int board[N][M], int row, int col, int num) {
    int i, j;
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;

    for (i = boxRow; i < boxRow + 3; i++) {
        for (j = boxCol; j < boxCol + 3; j++) {
            if (board[i][j] == num) {
                return false;
            }
        }
    }
    return true;
}

// Function to check if a number is valid in the Sudoku board
bool isValid(int board[N][M], int row, int col, int num) {
    return isValidRow(board, row, num) && isValidCol(board, col, num) && isValidBox(board, row, col, num);
}

// Function to solve the Sudoku board
void solveSudoku(int board[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            if (board[i][j] == 0) {
                int num = 1;
                while (!isValid(board, i, j, num)) {
                    num++;
                }
                board[i][j] = num;
            }
        }
    }
}

// Function to print the Sudoku board
void printBoard(int board[N][M]) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int board[N][M];
    initBoard(board);

    // Fill the board with random numbers
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }

    printf("Before solving:\n");
    printBoard(board);

    solveSudoku(board);

    printf("\nAfter solving:\n");
    printBoard(board);

    return 0;
}