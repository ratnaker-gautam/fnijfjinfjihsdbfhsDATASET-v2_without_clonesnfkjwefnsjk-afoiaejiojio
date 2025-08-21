//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Claude Shannon
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define N 9
#define MAX 9

int board[N][N] = { {0} };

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

void setBoard(int row, int col, int num) {
    board[row][col] = num;
}

void solveSudoku() {
    int i, j, k, num, row, col;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                for (num = 1; num <= MAX; num++) {
                    for (k = 0; k < N; k++) {
                        row = (i + k / N) % N;
                        col = (j + k % N) % N;
                        if ((row!= i || col!= j) && board[row][col] == num) {
                            break;
                        }
                    }
                    if (k == N) {
                        setBoard(i, j, num);
                        break;
                    }
                }
            }
        }
    }
}

int main() {
    int i, j;
    initBoard();
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = rand() % MAX + 1;
        }
    }
    printBoard();
    solveSudoku();
    printBoard();
    return 0;
}