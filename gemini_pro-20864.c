//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define N 9

int board[N][N];
int rows[N][N];
int cols[N][N];
int boxes[N][N];

int is_valid(int row, int col, int num) {
    return !rows[row][num] && !cols[col][num] && !boxes[row / 3 * 3 + col / 3][num];
}

void set_value(int row, int col, int num) {
    board[row][col] = num;
    rows[row][num] = 1;
    cols[col][num] = 1;
    boxes[row / 3 * 3 + col / 3][num] = 1;
}

void unset_value(int row, int col, int num) {
    board[row][col] = 0;
    rows[row][num] = 0;
    cols[col][num] = 0;
    boxes[row / 3 * 3 + col / 3][num] = 0;
}

int solve(int row, int col) {
    if (row == N) {
        return 1;
    }
    if (col == N) {
        return solve(row + 1, 0);
    }
    if (board[row][col] != 0) {
        return solve(row, col + 1);
    }
    for (int num = 1; num <= N; num++) {
        if (is_valid(row, col, num)) {
            set_value(row, col, num);
            if (solve(row, col + 1)) {
                return 1;
            }
            unset_value(row, col, num);
        }
    }
    return 0;
}

int main() {
    memset(board, 0, sizeof(board));
    memset(rows, 0, sizeof(rows));
    memset(cols, 0, sizeof(cols));
    memset(boxes, 0, sizeof(boxes));

    // Initialize the board with some values
    board[0][0] = 5;
    board[0][1] = 3;
    board[0][4] = 7;
    board[1][0] = 6;
    board[1][3] = 1;
    board[1][4] = 9;
    board[1][5] = 5;
    board[2][1] = 9;
    board[2][2] = 8;
    board[2][7] = 1;
    board[3][0] = 1;
    board[3][2] = 6;
    board[3][6] = 8;
    board[3][7] = 3;
    board[4][3] = 8;
    board[4][5] = 3;
    board[4][8] = 5;
    board[5][1] = 2;
    board[5][6] = 6;
    board[5][7] = 7;
    board[5][8] = 4;
    board[6][2] = 6;
    board[6][7] = 9;
    board[7][3] = 4;
    board[7][4] = 8;
    board[7][5] = 3;
    board[7][8] = 2;
    board[8][0] = 8;
    board[8][4] = 7;
    board[8][6] = 1;
    board[8][7] = 6;

    if (solve(0, 0)) {
        for (int row = 0; row < N; row++) {
            for (int col = 0; col < N; col++) {
                printf("%d ", board[row][col]);
            }
            printf("\n");
        }
    } else {
        printf("No solution found.\n");
    }

    return 0;
}