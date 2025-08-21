//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 9

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void generate_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
}

int is_valid_row(int board[SIZE][SIZE], int row, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

int is_valid_col(int board[SIZE][SIZE], int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

int is_valid_box(int board[SIZE][SIZE], int row, int col, int num) {
    int box_row = row - row % 3;
    int box_col = col - col % 3;
    for (int i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int is_valid_move(int board[SIZE][SIZE], int row, int col, int num) {
    return is_valid_row(board, row, num) && is_valid_col(board, col, num) && is_valid_box(board, row, col, num);
}

int solve_sudoku(int board[SIZE][SIZE]) {
    int empty_row, empty_col;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                empty_row = i;
                empty_col = j;
                break;
            }
        }
        if (empty_row!= -1 && empty_col!= -1) {
            break;
        }
    }
    if (empty_row == -1 || empty_col == -1) {
        return 1;
    }
    int num = 1;
    while (num <= 9) {
        if (is_valid_move(board, empty_row, empty_col, num)) {
            board[empty_row][empty_col] = num;
            if (solve_sudoku(board)) {
                return 1;
            }
            board[empty_row][empty_col] = 0;
        }
        num++;
    }
    return 0;
}

int main() {
    srand(time(0));
    int board[SIZE][SIZE];
    generate_board(board);
    print_board(board);
    if (solve_sudoku(board)) {
        printf("Sudoku solved!\n");
    } else {
        printf("Sudoku not solved.\n");
    }
    return 0;
}