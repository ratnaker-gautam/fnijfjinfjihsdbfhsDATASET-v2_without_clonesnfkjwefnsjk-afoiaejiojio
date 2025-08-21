//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: ultraprecise
#include <stdio.h>

#define MAX 9

int board[MAX][MAX];

void print_board(int board[MAX][MAX]) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void print_row(int board[MAX][MAX], int i) {
    int j;
    for (j = 0; j < MAX; j++) {
        printf("%d ", board[i][j]);
    }
    printf("\n");
}

void print_col(int board[MAX][MAX], int j) {
    int i;
    for (i = 0; i < MAX; i++) {
        printf("%d ", board[i][j]);
    }
    printf("\n");
}

int is_valid(int board[MAX][MAX], int i, int j, int num) {
    int x, y;
    for (x = 0; x < MAX; x++) {
        if (board[i][x] == num && j!= x) {
            return 0;
        }
    }
    for (y = 0; y < MAX; y++) {
        if (board[y][j] == num && i!= y) {
            return 0;
        }
    }
    for (x = 0; x < MAX; x++) {
        for (y = 0; y < MAX; y++) {
            if (board[x][y] == num && (x!= i || y!= j)) {
                return 0;
            }
        }
    }
    return 1;
}

int solve_sudoku(int board[MAX][MAX]) {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            if (board[i][j] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (is_valid(board, i, j, num)) {
                        board[i][j] = num;
                        if (solve_sudoku(board)) {
                            return 1;
                        }
                        board[i][j] = 0;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int i, j;
    for (i = 0; i < MAX; i++) {
        for (j = 0; j < MAX; j++) {
            board[i][j] = 0;
        }
    }

    print_board(board);
    solve_sudoku(board);
    print_board(board);

    return 0;
}