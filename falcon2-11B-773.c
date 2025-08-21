//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

void print_board(int board[][9], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%3d", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[][9], int size, int row, int col, int num) {
    for (int i = 0; i < size; i++) {
        if (board[i][col] == num) {
            return 0;
        }
        if (board[row][i] == num) {
            return 0;
        }
        if (board[3 * (row / 3) + i / 3][3 * (col / 3) + i % 3] == num) {
            return 0;
        }
    }
    return 1;
}

void solve_sudoku(int board[][9], int size) {
    int row, col, num;
    int found = 0;
    for (row = 0; row < size; row++) {
        for (col = 0; col < size; col++) {
            if (board[row][col] == 0) {
                found = 1;
                for (num = 1; num <= 9; num++) {
                    if (is_valid(board, size, row, col, num)) {
                        board[row][col] = num;
                        solve_sudoku(board, size);
                        if (found == 0) {
                            return;
                        }
                        board[row][col] = 0;
                    }
                }
                if (found == 1) {
                    printf("Error: no solution found\n");
                    return;
                }
            }
        }
    }
    printf("Sudoku solved successfully!\n");
}

int main() {
    int board[9][9] = {{0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0, 0}};
    solve_sudoku(board, 9);
    return 0;
}