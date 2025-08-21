//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20
#define DROPS 5000

int board[ROWS][COLS];
int drops = 0;

void initBoard() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            board[i][j] = 0;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int countAdjDrops(int row, int col) {
    int count = 0;
    if (row > 0 && board[row - 1][col] == 1) {
        count++;
    }
    if (col > 0 && board[row][col - 1] == 1) {
        count++;
    }
    if (row < ROWS - 1 && board[row + 1][col] == 1) {
        count++;
    }
    if (col < COLS - 1 && board[row][col + 1] == 1) {
        count++;
    }
    return count;
}

int main() {
    srand(time(NULL));
    initBoard();

    for (int i = 0; i < DROPS; ++i) {
        int row = rand() % ROWS;
        int col = rand() % COLS;

        if (board[row][col] == 0) {
            board[row][col] = 1;
            drops++;
        }
    }

    printf("Dropping %d drops of water...\n", drops);
    printBoard();

    return 0;
}