//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define NUM_ROWS SIZE
#define NUM_COLS SIZE

typedef struct {
    int row;
    int col;
} Point;

void init(int board[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard(int board[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int isValid(int row, int col, int board[NUM_ROWS][NUM_COLS]) {
    if (row >= 0 && row < NUM_ROWS && col >= 0 && col < NUM_COLS && board[row][col] == 0) {
        return 1;
    }
    return 0;
}

void percolate(int board[NUM_ROWS][NUM_COLS], Point p, int dir) {
    int row = p.row;
    int col = p.col;

    while (isValid(row, col, board)) {
        board[row][col] = 1;
        row += dir;
        col += dir;
    }
}

int main() {
    srand(time(NULL));

    int board[NUM_ROWS][NUM_COLS];
    init(board);

    int numPercolations = 0;

    while (numPercolations < NUM_ROWS * NUM_COLS) {
        Point p;
        p.row = rand() % NUM_ROWS;
        p.col = rand() % NUM_COLS;

        if (isValid(p.row, p.col, board)) {
            percolate(board, p, 1);
            numPercolations++;
        }
    }

    printBoard(board);

    return 0;
}