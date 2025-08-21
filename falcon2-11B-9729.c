//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

void print_board(int board[9][9], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[9][9], int row, int col, int value) {
    // Check if the value is already present in the row, column, or 3x3 box
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == value)
            return 0;
    }
    for (int i = 0; i < 9; i++) {
        if (board[i][col] == value)
            return 0;
    }
    int box_row = row - (row % 3);
    int box_col = col - (col % 3);
    for (int i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == value)
                return 0;
        }
    }
    return 1;
}

int solve_sudoku(int board[9][9]) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board[i][j] == 0) {
                for (int value = 1; value <= 9; value++) {
                    if (is_valid(board, i, j, value)) {
                        board[i][j] = value;
                        if (solve_sudoku(board))
                            return 1;
                        board[i][j] = 0;
                    }
                }
            }
        }
    }
    return 0;
}

int main() {
    int board[9][9] = {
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

    if (solve_sudoku(board)) {
        printf("Sudoku solved!\n");
        print_board(board, 9);
    } else {
        printf("No solution found.\n");
    }
    return 0;
}