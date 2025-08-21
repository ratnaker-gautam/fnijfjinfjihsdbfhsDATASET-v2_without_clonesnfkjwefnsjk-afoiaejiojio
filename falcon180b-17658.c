//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define POROSITY 0.5
#define DROPS 100
#define GRAVITY 1.0

int board[ROWS][COLS]; //The board where the percolation will take place
int numDrops; //The number of drops that have fallen
int numFalls; //The number of times drops have fallen

void initBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void addDrop() {
    int x = rand() % ROWS;
    int y = rand() % COLS;
    board[x][y] = 1;
    numDrops++;
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int sum = 0;
            if (i > 0 && board[i-1][j]) sum++;
            if (i < ROWS-1 && board[i+1][j]) sum++;
            if (j > 0 && board[i][j-1]) sum++;
            if (j < COLS-1 && board[i][j+1]) sum++;
            if (sum == 1 &&!board[i][j]) {
                board[i][j] = 1;
            } else if (sum > 1 && board[i][j]) {
                board[i][j] = 0;
            }
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    for (int i = 0; i < DROPS; i++) {
        addDrop();
        percolate();
        numFalls++;
    }
    printf("Number of drops: %d\n", numDrops);
    printf("Number of falls: %d\n", numFalls);
    return 0;
}