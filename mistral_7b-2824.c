//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 9
#define WIDTH 9

bool is_valid(int board[SIZE][WIDTH], int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return false;
        }
    }

    int box_x = col / 3 * 3;
    int box_y = row / 3 * 3;

    for (int i = box_y; i < box_y + 3; i++) {
        for (int j = box_x; j < box_x + 3; j++) {
            if (board[i][j] == num) {
                return false;
            }
        }
    }

    return true;
}

bool solve_sudoku(int board[SIZE][WIDTH]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 0) {
                for (int num = 1; num <= SIZE; num++) {
                    if (is_valid(board, i, j, num)) {
                        board[i][j] = num;
                        if (solve_sudoku(board)) {
                            return true;
                        } else {
                            board[i][j] = 0;
                        }
                    }
                }
                return false;
            }
        }
    }
    return true;
}

void print_board(int board[SIZE][WIDTH]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", board[i][j]);
            if (j % 3 == 2 && j < WIDTH - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i % 3 == 2 && i < SIZE - 1) {
            printf("-----");
            for (int j = 0; j < WIDTH; j++) {
                printf("---");
            }
            printf("---\n");
        }
    }
}

int main() {
    int board[SIZE][WIDTH] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 2, 0, 0, 0, 0, 0, 6},
        {0, 6, 0, 0, 2, 8, 0, 0, 0},
        {0, 0, 0, 4, 1, 9, 0, 5, 0},
        {0, 0, 5, 0, 8, 0, 0, 7, 9}
    };

    if (solve_sudoku(board)) {
        print_board(board);
    } else {
        printf("Cannot solve this Sudoku puzzle.\n");
    }

    return 0;
}