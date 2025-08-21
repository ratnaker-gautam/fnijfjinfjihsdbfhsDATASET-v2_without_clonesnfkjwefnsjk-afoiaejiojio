//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 9
#define MAX_NUM 9

int board[MAX_SIZE][MAX_SIZE];

void generate_board(int board[][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board(int board[][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[][MAX_SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    for (i = 0; i < MAX_SIZE; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    int start_row = row - row % 3;
    int start_col = col - col % 3;
    for (i = start_row; i < start_row + 3; i++) {
        for (j = start_col; j < start_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void solve_board(int board[][MAX_SIZE]) {
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            if (board[i][j] == 0) {
                int num = 1;
                while (num <= MAX_NUM && is_valid(board, i, j, num)) {
                    board[i][j] = num;
                    num++;
                }
                if (num > MAX_NUM) {
                    board[i][j] = 0;
                    return;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int board[MAX_SIZE][MAX_SIZE];
    generate_board(board);
    int i, j;
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = rand() % MAX_NUM + 1;
        }
    }
    print_board(board);
    solve_board(board);
    print_board(board);
    return 0;
}