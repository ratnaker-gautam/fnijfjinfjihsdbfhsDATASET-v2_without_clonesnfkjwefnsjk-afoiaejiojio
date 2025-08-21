//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

int board[SIZE][SIZE];

void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void setBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

int isValid(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return 0;
        }
    }
    int subRow = (row / 3) * 3;
    int subCol = (col / 3) * 3;
    for (i = subRow; i < subRow + 3; i++) {
        for (j = subCol; j < subCol + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void solveBoard(int board[SIZE][SIZE], int row, int col) {
    if (row == SIZE - 1 && col == SIZE - 1) {
        printBoard(board);
        exit(0);
    }
    if (col == SIZE - 1) {
        row++;
        col = 0;
    } else {
        col++;
    }
    if (board[row][col] == 0) {
        int num = 1;
        while (!isValid(board, row, col, num)) {
            num++;
        }
        board[row][col] = num;
        solveBoard(board, row, col);
    } else {
        solveBoard(board, row, col);
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % SIZE + 1;
        }
    }
    printf("Original Board:\n");
    printBoard(board);
    solveBoard(board, 0, 0);
    return 0;
}