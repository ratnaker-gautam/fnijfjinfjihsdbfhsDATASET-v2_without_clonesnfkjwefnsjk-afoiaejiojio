//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 9

int isValid(int board[MAX_SIZE][MAX_SIZE], int row, int col, int val) {
    // Check row
    for (int i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == val && row!= i) {
            return 0;
        }
    }

    // Check column
    for (int i = 0; i < MAX_SIZE; i++) {
        if (board[i][col] == val && col!= i) {
            return 0;
        }
    }

    // Check sub-grid
    int sub_grid_x = row / 3 * 3;
    int sub_grid_y = col / 3 * 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[sub_grid_x + i][sub_grid_y + j] == val && (sub_grid_x + i!= row || sub_grid_y + j!= col)) {
                return 0;
            }
        }
    }

    return 1;
}

int solveSudoku(int board[MAX_SIZE][MAX_SIZE]) {
    int solved = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                for (int val = 1; val <= 9; val++) {
                    if (isValid(board, i, j, val)) {
                        board[i][j] = val;
                        if (solveSudoku(board)) {
                            solved = 1;
                            break;
                        }
                        board[i][j] = 0;
                    }
                }
                if (solved == 1) {
                    break;
                }
            }
        }
        if (solved == 1) {
            break;
        }
    }

    if (solved == 0) {
        return 0;
    } else {
        return 1;
    }
}

int main() {
    int board[MAX_SIZE][MAX_SIZE] = {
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

    solveSudoku(board);

    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}