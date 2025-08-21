//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 500
#define THRESHOLD 3

int board[ROWS][COLS] = {0};
int drops = 0;
int threshold = THRESHOLD;

void initBoard() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            board[i][j] = -1;
        }
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (board[i][j] == -1) {
                printf(" ");
            } else {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

void percolate(int x, int y) {
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
        return;
    }

    if (board[x][y] == -1) {
        return;
    }

    if (board[x][y] >= threshold) {
        board[x][y] = -1;
        drops++;
    } else {
        board[x][y]++;
    }
}

void checkNeighbors(int x, int y) {
    percolate(x - 1, y);
    percolate(x + 1, y);
    percolate(x, y - 1);
    percolate(x, y + 1);
}

int main() {
    srand(time(NULL));

    initBoard();

    for (int i = 0; i < DROPS; ++i) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (board[x][y] == -1) {
            board[x][y] = 1;
        }
    }

    for (int i = 0; i < DROPS; ++i) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (board[x][y] == -1) {
            board[x][y] = 1;
        }
    }

    for (int i = 0; i < DROPS; ++i) {
        int x = rand() % ROWS;
        int y = rand() % COLS;

        if (board[x][y] == -1) {
            board[x][y] = 1;
        }
    }

    printBoard();

    return 0;
}