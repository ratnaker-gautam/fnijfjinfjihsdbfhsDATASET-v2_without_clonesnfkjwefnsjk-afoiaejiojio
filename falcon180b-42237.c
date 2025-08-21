//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: modular
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX_SIZE 9
#define MAX_VALUE 9

void print_board(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void generate_board(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = rand() % MAX_VALUE;
        }
    }
}

int is_valid(int board[MAX_SIZE][MAX_SIZE], int row, int col, int value) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == value) {
            return 0;
        }
    }
    for (j = 0; j < MAX_SIZE; j++) {
        if (board[j][col] == value) {
            return 0;
        }
    }
    int box_row = row - row % MAX_SIZE;
    int box_col = col - col % MAX_SIZE;
    for (i = box_row; i < box_row + MAX_SIZE; i++) {
        for (j = box_col; j < box_col + MAX_SIZE; j++) {
            if (board[i][j] == value) {
                return 0;
            }
        }
    }
    return 1;
}

void solve_board(int board[MAX_SIZE][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                int value = rand() % MAX_VALUE + 1;
                while (!is_valid(board, i, j, value)) {
                    value = rand() % MAX_VALUE + 1;
                }
                board[i][j] = value;
            }
        }
    }
}

int main() {
    int board[MAX_SIZE][MAX_SIZE];
    srand(time(NULL));
    generate_board(board);
    printf("Before solving:\n");
    print_board(board);
    solve_board(board);
    printf("After solving:\n");
    print_board(board);
    return 0;
}