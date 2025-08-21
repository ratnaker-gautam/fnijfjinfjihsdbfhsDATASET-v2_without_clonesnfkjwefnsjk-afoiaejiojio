//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

int sudoku_solve(int board[9][9], int row, int col) {
    if (row == 9 && col == 9) {
        return 1;
    }
    
    int num = 0;
    for (int i = 1; i <= 9; i++) {
        if (is_valid(board, row, col, i)) {
            board[row][col] = i;
            if (sudoku_solve(board, row + 1, col) || sudoku_solve(board, row, col + 1)) {
                return 1;
            }
            board[row][col] = 0;
        }
    }
    return 0;
}

int is_valid(int board[9][9], int row, int col, int num) {
    for (int i = 0; i < 9; i++) {
        if (board[row][i] == num || board[i][col] == num || board[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == num) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int board[9][9] = {{0, 0, 0, 0, 0, 0, 0, 0, 0}, // 0 = empty, 1 = filled
                    {0, 0, 0, 0, 0, 0, 0, 0, 0}, // 0 = empty, 1 = filled
                    {0, 0, 0, 0, 0, 0, 0, 0, 0}, // 0 = empty, 1 = filled
                    {0, 0, 0, 0, 0, 0, 0, 0, 0}, // 0 = empty, 1 = filled
                    {0, 0, 0, 0, 0, 0, 0, 0, 0}, // 0 = empty, 1 = filled
                    {0, 0, 0, 0, 0, 0, 0, 0, 0}, // 0 = empty, 1 = filled
                    {0, 0, 0, 0, 0, 0, 0, 0, 0}, // 0 = empty, 1 = filled
                    {0, 0, 0, 0, 0, 0, 0, 0, 0}, // 0 = empty, 1 = filled
                    {0, 0, 0, 0, 0, 0, 0, 0, 0}}; // 0 = empty, 1 = filled

    int solved = sudoku_solve(board, 0, 0);

    if (solved) {
        printf("Sudoku solved!\n");
    } else {
        printf("Sudoku not solved.\n");
    }

    return 0;
}