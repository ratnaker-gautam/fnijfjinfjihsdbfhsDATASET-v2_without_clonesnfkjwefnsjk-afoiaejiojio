//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9

// Function to print the Sudoku board
void printBoard(int board[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a number is valid in a row
int isValidRow(int board[MAX_SIZE][MAX_SIZE], int row, int num) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a column
int isValidCol(int board[MAX_SIZE][MAX_SIZE], int col, int num) {
    for (int i = 0; i < MAX_SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a number is valid in a 3x3 box
int isValidBox(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (int i = boxRow; i < boxRow + 3; i++) {
        for (int j = boxCol; j < boxCol + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku board
int solveSudoku(int board[MAX_SIZE][MAX_SIZE]) {
    int row, col;
    for (row = 0; row < MAX_SIZE; row++) {
        for (col = 0; col < MAX_SIZE; col++) {
            if (board[row][col] == 0) {
                for (int num = 1; num <= MAX_SIZE; num++) {
                    if (isValidRow(board, row, num) && isValidCol(board, col, num) && isValidBox(board, row, col, num)) {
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

// Function to generate a random Sudoku board
void generateBoard(int board[MAX_SIZE][MAX_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            board[i][j] = rand() % MAX_SIZE + 1;
        }
    }
}

// Main function
int main() {
    int board[MAX_SIZE][MAX_SIZE];
    generateBoard(board);
    printf("Original board:\n");
    printBoard(board);

    if (solveSudoku(board)) {
        printf("\nSolved board:\n");
        printBoard(board);
    } else {
        printf("\nUnsolvable board.\n");
    }

    return 0;
}