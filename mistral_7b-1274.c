//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: rigorous
/*
 * Sudoku Solver using Backtracking Algorithm
 * This program solves a given 9x9 Sudoku puzzle using the Backtracking Algorithm.
 */

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define SIZE 9

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++)
            printf("%d ", board[i][j]);
        printf("\n");
    }
}

bool is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; i++)
        if (board[row][i] == num || board[i][col] == num)
            return false;

    int box_row = row - row % 3;
    int box_col = col - col % 3;

    for (int i = box_row; i < box_row + 3; i++)
        for (int j = box_col; j < box_col + 3; j++)
            if (board[i][j] == num)
                return false;

    return true;
}

bool solve_sudoku(int board[SIZE][SIZE], int row, int col) {
    if (col == SIZE) {
        col = 0;
        row++;

        if (row == SIZE)
            return true;
    }

    if (board[row][col] != 0)
        return solve_sudoku(board, row, col + 1);

    for (int num = 1; num <= SIZE; num++) {
        if (is_valid(board, row, col, num)) {
            board[row][col] = num;

            if (solve_sudoku(board, row, col + 1))
                return true;

            board[row][col] = 0;
        }
    }

    return false;
}

int main(void) {
    int board[SIZE][SIZE] = {
        {3, 0, 6, 5, 0, 8, 4, 0, 0},
        {5, 2, 0, 0, 0, 0, 0, 0, 0},
        {0, 8, 7, 0, 0, 0, 0, 3, 1},
        {0, 0, 3, 0, 1, 0, 0, 8, 0},
        {9, 0, 0, 8, 6, 3, 0, 0, 5},
        {0, 5, 0, 0, 9, 0, 6, 0, 0},
        {1, 3, 0, 0, 0, 0, 2, 5, 0},
        {0, 0, 0, 0, 0, 0, 0, 7, 4},
        {0, 0, 5, 2, 0, 6, 3, 0, 0}
    };

    if (solve_sudoku(board, 0, 0)) {
        printf("Solution:\n");
        print_board(board);
    } else {
        printf("No solution exists.\n");
    }

    return 0;
}