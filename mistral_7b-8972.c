//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 9

void print_matrix(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j)
            printf("%d ", board[i][j]);
        printf("\n");
    }
    printf("\n");
}

bool is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; ++i) {
        if (board[row][i] == num) return false;
        if (board[i][col] == num) return false;
    }

    int box_row = row - row % 3, box_col = col - col % 3;
    for (int i = box_row; i < box_row + 3; ++i) {
        for (int j = box_col; j < box_col + 3; ++j) {
            if (board[i][j] == num) return false;
        }
    }
    return true;
}

bool solve_sudoku(int board[SIZE][SIZE], int row, int col) {
    if (row == SIZE) return true;

    if (col == SIZE) return solve_sudoku(board, row + 1, 0);

    if (board[row][col] != 0) return solve_sudoku(board, row, col + 1);

    for (int num = 1; num <= SIZE; ++num) {
        if (is_valid(board, row, col, num)) {
            board[row][col] = num;
            if (solve_sudoku(board, row, col + 1)) return true;
            board[row][col] = 0;
        }
    }
    return false;
}

bool read_sudoku(int board[SIZE][SIZE], char str[SIZE][SIZE * SIZE + 1]) {
    int index = 0;
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (str[i][j] == '.') {
                board[i][j] = 0;
            } else {
                board[i][j] = str[i][j] - '0';
                index += 2;
                if (j < SIZE - 1) index++;
            }
        }
        if (i < SIZE - 1) index++;
    }
    return true;
}

int main() {
    int board[SIZE][SIZE];
    char str[SIZE][SIZE * SIZE + 1] = {0};

    printf("Enter a Sudoku puzzle:\n");
    fgets(str, SIZE * SIZE * 2, stdin);
    read_sudoku(board, str);
    print_matrix(board);

    if (solve_sudoku(board, 0, 0)) print_matrix(board);
    else printf("No solution exists.\n");

    return 0;
}