//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int isValid(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    for (j = 0; j < SIZE; j++) {
        if (board[j][col] == num) {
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

void solveBoard(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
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

int main() {
    int board[SIZE][SIZE];
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
    printBoard(board);
    solveBoard(board);
    printBoard(board);
    return 0;
}