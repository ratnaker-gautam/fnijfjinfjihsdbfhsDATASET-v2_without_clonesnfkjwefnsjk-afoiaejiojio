//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000

int board[ROWS][COLS];
int numDrops;

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
    numDrops = 0;
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void dropPercolation() {
    int r = rand() % ROWS;
    int c = rand() % COLS;
    if (board[r][c] == 1) {
        board[r][c] = 0;
        numDrops++;
    }
}

int checkForPercolation() {
    int topRow = 0;
    int bottomRow = ROWS - 1;
    while (topRow < bottomRow) {
        if (board[topRow][0] == 1 && board[bottomRow][COLS - 1] == 1) {
            return 1;
        }
        topRow++;
        bottomRow--;
    }
    return 0;
}

int main() {
    initBoard();
    printf("Initial board:\n");
    printBoard();
    for (int i = 0; i < DROPS; i++) {
        dropPercolation();
        printf("\nDrop %d:\n", i + 1);
        printBoard();
        if (checkForPercolation()) {
            printf("Percolation occurred after %d drops.\n", numDrops);
            break;
        }
    }
    return 0;
}