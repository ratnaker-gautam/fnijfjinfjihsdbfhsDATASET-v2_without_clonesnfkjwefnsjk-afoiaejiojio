//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define N 9

int board[N][N];
int flag[N][N];

void initBoard() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void inputBoard() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            scanf("%d", &board[i][j]);
        }
    }
}

int checkRow(int row, int num) {
    int i, j;
    for (i = 0; i < N; i++) {
        if (board[row][i] == num) {
            return 0;
        }
    }
    return 1;
}

int checkCol(int col, int num) {
    int i, j;
    for (i = 0; i < N; i++) {
        if (board[i][col] == num) {
            return 0;
        }
    }
    return 1;
}

int checkBox(int row, int col, int num) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (i == row && j == col) {
                continue;
            }
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void backtrack(int row, int col) {
    if (row == N) {
        printBoard();
        printf("\n");
        return;
    }
    int i, j;
    for (i = 0; i < N; i++) {
        if (checkRow(row, i) && checkCol(col, i) && checkBox(row, col, i)) {
            board[row][col] = i;
            flag[row][col] = 1;
            backtrack(row + 1, 0);
        }
    }
}

int main() {
    initBoard();
    inputBoard();
    int row, col;
    for (row = 0; row < N; row++) {
        for (col = 0; col < N; col++) {
            if (board[row][col] == 0) {
                backtrack(row, col);
            }
        }
    }
    return 0;
}