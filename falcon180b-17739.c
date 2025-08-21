//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20

int board[ROWS][COLS] = {0};
int visited[ROWS][COLS] = {0};
int count = 0;

void initBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
            visited[i][j] = 0;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate(int x, int y) {
    int i, j, k;
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
        return;
    }
    if (visited[x][y]) {
        return;
    }
    visited[x][y] = 1;
    count++;
    if (board[x][y] == 1) {
        board[x][y] = 2;
        percolate(x - 1, y);
        percolate(x + 1, y);
        percolate(x, y - 1);
        percolate(x, y + 1);
    }
}

int main() {
    int i, j;
    srand(time(NULL));
    initBoard();
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (rand() % 2 == 0) {
                board[i][j] = 1;
            }
        }
    }
    printBoard();
    percolate(0, 0);
    printf("Total number of clusters: %d\n", count);
    return 0;
}