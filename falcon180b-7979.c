//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3

void initBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

int countAdjDrops(char board[ROWS][COLS], int row, int col) {
    int count = 0;
    if (row > 0 && board[row - 1][col] == '*') {
        count++;
    }
    if (col > 0 && board[row][col - 1] == '*') {
        count++;
    }
    if (row < ROWS - 1 && board[row + 1][col] == '*') {
        count++;
    }
    if (col < COLS - 1 && board[row][col + 1] == '*') {
        count++;
    }
    return count;
}

void drop(char board[ROWS][COLS], int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS && board[row][col] == '.') {
        board[row][col] = '*';
    }
}

int main() {
    srand(time(0));

    char board[ROWS][COLS];
    initBoard(board);

    for (int i = 0; i < DROPS; i++) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (countAdjDrops(board, row, col) == THRESHOLD) {
            drop(board, row, col);
        }
    }

    printf("Percolation Simulation:\n");
    printBoard(board);

    return 0;
}