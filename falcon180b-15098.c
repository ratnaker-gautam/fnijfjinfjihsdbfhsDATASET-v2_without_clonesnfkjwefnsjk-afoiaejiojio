//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#define MAX_SIZE 9

// Function to check if a number is valid for a given row, column and box
int isValid(int board[MAX_SIZE][MAX_SIZE], int num, int row, int col, int box) {
    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i + startRow][j + startCol] == num) {
                return 0;
            }
        }
    }
    return 1;
}

// Function to solve the Sudoku puzzle
int solveSudoku(int board[MAX_SIZE][MAX_SIZE]) {
    int row, col;
    for (row = 0; row < MAX_SIZE; row++) {
        for (col = 0; col < MAX_SIZE; col++) {
            if (board[row][col] == 0) {
                for (int num = 1; num <= MAX_SIZE; num++) {
                    if (isValid(board, num, row, col, 0)) {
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

// Function to print the Sudoku board
void printSudoku(int board[MAX_SIZE][MAX_SIZE]) {
    int row, col;
    for (row = 0; row < MAX_SIZE; row++) {
        for (col = 0; col < MAX_SIZE; col++) {
            printf("%d ", board[row][col]);
        }
        printf("\n");
    }
}

int main() {
    int board[MAX_SIZE][MAX_SIZE];
    int row, col;
    srand(time(NULL));
    for (row = 0; row < MAX_SIZE; row++) {
        for (col = 0; col < MAX_SIZE; col++) {
            board[row][col] = rand() % MAX_SIZE + 1;
        }
    }
    printSudoku(board);
    if (solveSudoku(board)) {
        printf("Sudoku solved!\n");
    } else {
        printf("Sudoku not solved.\n");
    }
    return 0;
}