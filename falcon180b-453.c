//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

typedef struct {
    int row;
    int col;
} Cell;

void createBoard(Cell board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j].row = i;
            board[i][j].col = j;
        }
    }
}

void printBoard(Cell board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("(%d,%d) ", board[i][j].row, board[i][j].col);
        }
        printf("\n");
    }
}

int isValid(Cell board[ROWS][COLS], int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        return 1;
    }
    return 0;
}

int countNeighbors(Cell board[ROWS][COLS], int row, int col) {
    int count = 0;
    if (isValid(board, row - 1, col)) {
        count++;
    }
    if (isValid(board, row + 1, col)) {
        count++;
    }
    if (isValid(board, row, col - 1)) {
        count++;
    }
    if (isValid(board, row, col + 1)) {
        count++;
    }
    return count;
}

void percolate(Cell board[ROWS][COLS]) {
    int row, col;
    for (row = 0; row < ROWS; row++) {
        for (col = 0; col < COLS; col++) {
            if (board[row][col].row == -1 && board[row][col].col == -1) {
                int neighbors = countNeighbors(board, row, col);
                if (neighbors == 3) {
                    board[row][col].row = row;
                    board[row][col].col = col;
                }
            }
        }
    }
}

int main() {
    srand(time(0));
    Cell board[ROWS][COLS];
    createBoard(board);
    percolate(board);
    printBoard(board);
    return 0;
}