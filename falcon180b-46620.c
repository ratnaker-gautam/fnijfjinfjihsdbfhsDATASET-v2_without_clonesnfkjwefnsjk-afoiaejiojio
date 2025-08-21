//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3

int board[ROWS][COLS];
int drops = 0;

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
            if (board[i][j] == 1) {
                printf("X ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int countAdjacentDrops(int row, int col) {
    int count = 0;
    if (row > 0 && board[row - 1][col] == 1) count++;
    if (col > 0 && board[row][col - 1] == 1) count++;
    if (row < ROWS - 1 && board[row + 1][col] == 1) count++;
    if (col < COLS - 1 && board[row][col + 1] == 1) count++;
    return count;
}

void percolate(int row, int col) {
    if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
        int adjacentDrops = countAdjacentDrops(row, col);
        if (board[row][col] == 0 && adjacentDrops == THRESHOLD) {
            board[row][col] = 1;
            drops++;
        } else if (board[row][col] == 1 && adjacentDrops < THRESHOLD) {
            board[row][col] = 0;
            drops--;
        }
    }
}

void simulate() {
    srand(time(NULL));
    initBoard();
    int row, col;
    for (int i = 0; i < DROPS; i++) {
        row = rand() % ROWS;
        col = rand() % COLS;
        percolate(row, col);
    }
    printBoard();
    printf("Total drops: %d\n", drops);
}

int main() {
    simulate();
    return 0;
}