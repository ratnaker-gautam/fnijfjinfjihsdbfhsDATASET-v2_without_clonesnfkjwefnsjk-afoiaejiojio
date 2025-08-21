//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3
#define WALL '#'
#define PATH '.'
#define DROP '*'

int main() {
    int board[ROWS][COLS];
    int i, j, count = 0;
    int topRow, leftCol;
    int numDrops = 0;
    int thresholdReached = 0;
    srand(time(NULL));

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = WALL;
        }
    }

    topRow = rand() % ROWS;
    leftCol = rand() % COLS;

    board[topRow][leftCol] = PATH;

    while (numDrops < DROPS) {
        if (thresholdReached) {
            break;
        }

        i = rand() % ROWS;
        j = rand() % COLS;

        if (board[i][j] == WALL) {
            board[i][j] = DROP;
            numDrops++;

            if (i > topRow) {
                topRow = i;
            }

            if (j < leftCol) {
                leftCol = j;
            }

            if (i - topRow >= THRESHOLD && j - leftCol >= THRESHOLD) {
                thresholdReached = 1;
            }
        }
    }

    printf("Percolation Simulation Results:\n");
    printf("Total Drops: %d\n", numDrops);
    printf("Top Row: %d\n", topRow);
    printf("Left Column: %d\n", leftCol);

    if (thresholdReached) {
        printf("Threshold Reached\n");
    } else {
        printf("Threshold Not Reached\n");
    }

    return 0;
}