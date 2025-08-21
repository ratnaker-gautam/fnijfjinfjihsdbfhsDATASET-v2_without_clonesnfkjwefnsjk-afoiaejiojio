//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROP_RATE 0.5
#define NUM_DROPS 100

enum CellState {
    EMPTY,
    FULL
};

struct Cell {
    enum CellState state;
    int numDrops;
};

void initBoard(struct Cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].state = EMPTY;
            board[i][j].numDrops = 0;
        }
    }
}

void percolate(struct Cell board[SIZE][SIZE], int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) {
        return;
    }

    if (board[x][y].state == EMPTY) {
        board[x][y].state = FULL;
        board[x][y].numDrops = 1;
    } else if (board[x][y].numDrops < (int)(DROP_RATE * NUM_DROPS)) {
        board[x][y].numDrops++;
    }
}

void displayBoard(struct Cell board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j].state == EMPTY) {
                printf(".");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    struct Cell board[SIZE][SIZE];
    initBoard(board);

    for (int i = 0; i < NUM_DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        percolate(board, x, y);
    }

    displayBoard(board);

    return 0;
}