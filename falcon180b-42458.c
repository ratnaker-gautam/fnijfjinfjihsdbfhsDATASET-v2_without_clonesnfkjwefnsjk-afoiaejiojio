//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500

// Function prototypes
void initBoard(char board[ROWS][COLS]);
void printBoard(const char board[ROWS][COLS]);
int isValidMove(const char board[ROWS][COLS], int row, int col);
void percolate(char board[ROWS][COLS], int row, int col);

int main() {
    srand(time(NULL));

    char board[ROWS][COLS];
    initBoard(board);

    int dropsLeft = DROPS;

    while (dropsLeft > 0) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        if (isValidMove(board, row, col)) {
            board[row][col] = '*';
            percolate(board, row, col);
            dropsLeft--;
        }
    }

    printBoard(board);

    return 0;
}

void initBoard(char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '.';
        }
    }
}

void printBoard(const char board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(const char board[ROWS][COLS], int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return 0;
    }

    if (board[row][col]!= '.') {
        return 0;
    }

    return 1;
}

void percolate(char board[ROWS][COLS], int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }

    if (board[row][col] == '*') {
        board[row][col] = '.';
        return;
    }

    if (board[row][col] == '.') {
        board[row][col] = '*';
    }

    percolate(board, row - 1, col);
    percolate(board, row + 1, col);
    percolate(board, row, col - 1);
    percolate(board, row, col + 1);
}