//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_VALUE 9

// Function to check if a number is valid in a given row
int isValidRow(int board[MAX_SIZE][MAX_SIZE], int row, int num) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a given column
int isValidCol(int board[MAX_SIZE][MAX_SIZE], int col, int num) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a given 3x3 box
int isValidBox(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;
    for (int i = boxRow; i < boxRow + 3; i++) {
        for (int j = boxCol; j < boxCol + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to check if a number is valid in a given cell
int isValidCell(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    return isValidRow(board, row, num) && isValidCol(board, col, num) && isValidBox(board, row, col, num);
}

// Function to print the board
void printBoard(int board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to generate a random board
void generateBoard(int board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            board[i][j] = rand() % MAX_VALUE + 1;
        }
    }
}

// Function to solve the Sudoku
int solveSudoku(int board[MAX_SIZE][MAX_SIZE]) {
    int row, col;
    for (row = 0; row < MAX_SIZE; row++) {
        for (col = 0; col < MAX_SIZE; col++) {
            if (board[row][col] == 0) {
                for (int num = 1; num <= MAX_VALUE; num++) {
                    if (isValidCell(board, row, col, num)) {
                        board[row][col] = num;
                        if (solveSudoku(board)) {
                            return 1;
                        } else {
                            board[row][col] = 0;
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int board[MAX_SIZE][MAX_SIZE];
    generateBoard(board);
    printBoard(board);
    if (solveSudoku(board)) {
        printf("Solved Sudoku:\n");
        printBoard(board);
    } else {
        printf("Unsolvable Sudoku\n");
    }
    return 0;
}