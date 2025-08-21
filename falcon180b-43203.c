//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

typedef struct {
    int row;
    int col;
} Cell;

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return 0;
        }
    }
    int box_row = (row / 3) * 3;
    int box_col = (col / 3) * 3;
    for (int i = box_row; i < box_row + 3; i++) {
        for (int j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int solve(int board[SIZE][SIZE]) {
    int empty_row, empty_col;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                empty_row = i;
                empty_col = j;
                break;
            }
        }
    }
    int num = 1;
    while (num <= SIZE) {
        if (is_valid(board, empty_row, empty_col, num)) {
            board[empty_row][empty_col] = num;
            if (solve(board)) {
                return 1;
            } else {
                board[empty_row][empty_col] = 0;
            }
        }
        num++;
    }
    return 0;
}

int main() {
    int board[SIZE][SIZE];
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = rand() % SIZE + 1;
        }
    }
    printf("Original Board:\n");
    print_board(board);
    if (solve(board)) {
        printf("\nSolved Board:\n");
        print_board(board);
    } else {
        printf("\nNo Solution Found!\n");
    }
    return 0;
}