//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define MAX_VALUE 9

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
int isValidRow(int board[SIZE][SIZE], int row, int col, int value) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == value) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a value is valid in a column
int isValidCol(int board[SIZE][SIZE], int row, int col, int value) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board[i][col] == value) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a value is valid in a 3x3 box
int isValidBox(int board[SIZE][SIZE], int row, int col, int value) {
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

// Function to check if a value is valid in a cell
int isValid(int board[SIZE][SIZE], int row, int col, int value) {
    return isValidRow(board, row, col, value) && isValidCol(board, row, col, value) && isValidBox(board, row, col, value);
}

// Function to solve the Sudoku puzzle
int solve(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                int value = 1;
                while (!isValid(board, i, j, value)) {
                    value++;
                }
                board[i][j] = value;
            }
        }
    }
    return 1;
}

// Function to generate a random Sudoku puzzle
void generate(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % MAX_VALUE + 1;
        }
    }
}

int main() {
    int board[SIZE][SIZE];
    int i, j;

    srand(time(NULL));
    generate(board);
    printBoard(board);

    solve(board);
    printf("\n");
    printBoard(board);

    return 0;
}