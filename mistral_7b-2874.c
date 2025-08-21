//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 9

bool isValid(int board[SIZE][SIZE], int num, int row, int col) {
    for (int i = 0; i < SIZE; i++) {
        if (board[row][i] == num)
            return false;
        if (board[i][col] == num)
            return false;
    }

    int box_x = col / 3;
    int box_y = row / 3;

    for (int i = box_y * 3; i < box_y * 3 + 3; i++) {
        for (int j = box_x * 3; j < box_x * 3 + 3; j++) {
            if (board[i][j] == num)
                return false;
        }
    }

    return true;
}

bool solveSudoku(int board[SIZE][SIZE], int row, int col) {
    if (row >= SIZE && col >= SIZE)
        return true;

    if (board[row][col] != 0) {
        if (solveSudoku(board, row, col + 1))
            return true;
    } else {
        for (int num = 1; num <= SIZE; num++) {
            if (isValid(board, num, row, col)) {
                board[row][col] = num;
                if (solveSudoku(board, row, col + 1))
                    return true;
                board[row][col] = 0;
            }
        }

        return false;
    }
}

void printSudoku(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (j != 0)
                printf("|");
            if (board[i][j] == 0)
                printf(". ");
            else
                printf("%d ", board[i][j]);
        }
        printf("\n");
        if (i != SIZE - 1)
            printf("-----------\n");
    }
}

int main() {
    int board[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    if (solveSudoku(board, 0, 0))
        printSudoku(board);
    else
        printf("Unable to solve the Sudoku puzzle.\n");

    return 0;
}