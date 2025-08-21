//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void initBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int countNeighbors(int board[ROWS][COLS], int row, int col) {
    int count = 0;
    if (row > 0 && board[row - 1][col] == 1) {
        count++;
    }
    if (row < ROWS - 1 && board[row + 1][col] == 1) {
        count++;
    }
    if (col > 0 && board[row][col - 1] == 1) {
        count++;
    }
    if (col < COLS - 1 && board[row][col + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int board[ROWS][COLS], int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    if (board[row][col] == 0) {
        board[row][col] = 1;
    }
}

int main() {
    srand(time(0));
    int board[ROWS][COLS];
    initBoard(board);

    int numPercolations = 0;
    while (numPercolations < 100) {
        int row = rand() % ROWS;
        int col = rand() % COLS;
        if (board[row][col] == 0) {
            percolate(board, row, col);
            numPercolations++;
        }
    }

    printf("After %d percolations:\n", numPercolations);
    printBoard(board);

    return 0;
}