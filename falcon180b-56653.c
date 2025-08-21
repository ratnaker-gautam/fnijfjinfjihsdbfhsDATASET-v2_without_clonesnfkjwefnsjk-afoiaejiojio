//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define DROPS 100

int board[ROWS][COLS];
int drops;

void initBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void drawBoard() {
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

int countDrops() {
    int i, j, count = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}

int main() {
    int i, j, k;
    srand(time(NULL));
    initBoard();
    for (k = 0; k < DROPS; k++) {
        i = rand() % ROWS;
        j = rand() % COLS;
        if (board[i][j] == 0 && (i > 0 && board[i - 1][j] == 1) || (i < ROWS - 1 && board[i + 1][j] == 1)) {
            board[i][j] = 1;
        }
    }
    drawBoard();
    printf("Total Drops: %d\n", countDrops());
    return 0;
}