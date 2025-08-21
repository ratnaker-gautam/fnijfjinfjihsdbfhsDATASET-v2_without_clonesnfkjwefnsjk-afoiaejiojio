//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define SIZE 100
#define DROPS 1000
#define ROWS 20
#define COLS 20

int board[ROWS][COLS];

void initBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void addDrop(int x, int y) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[(x + i) % ROWS][(y + j) % COLS] == 1) {
                board[(x + i) % ROWS][(y + j) % COLS] = 0;
            }
        }
    }
}

int main() {
    int i, j, k, x, y, count = 0;
    initBoard();
    for (k = 0; k < DROPS; k++) {
        x = rand() % ROWS;
        y = rand() % COLS;
        if (board[x][y] == 0) {
            board[x][y] = 1;
            count++;
        }
    }
    printf("Initial board:\n");
    printBoard();
    printf("Number of drops: %d\n", count);
    return 0;
}