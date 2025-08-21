//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 9

bool valid(int board[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num) return false;
    }

    int box_x = col / 3 * 3;
    int box_y = row / 3 * 3;

    for (int i = box_y; i < box_y + 3; i++) {
        for (int j = box_x; j < box_x + 3; j++) {
            if (board[i][j] == num) return false;
        }
    }

    return true;
}

bool solveSudoku(int board[SIZE][SIZE], int row, int col) {
    if (row > SIZE || col > SIZE) return true;

    if (board[row][col] != 0) return solveSudoku(board, row, col + 1);

    for (int num = 1; num <= SIZE; num++) {
        if (valid(board, row, col, num)) {
            board[row][col] = num;
            if (solveSudoku(board, row, col + 1)) return true;
            board[row][col] = 0;
        }
    }

    return false;
}

void printSudoku(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int board[SIZE][SIZE];

    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % (SIZE + 1);
        }
    }

    bool solved = solveSudoku(board, 0, 0);

    if (solved) {
        printf("Sudoku solved:\n");
        printSudoku(board);
    } else {
        printf("Could not solve Sudoku.\n");
    }

    return 0;
}