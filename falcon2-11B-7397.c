//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

#define BOARD_SIZE 10

typedef struct {
    int x, y;
} Coordinate;

void initializeBoard(int board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(int board[BOARD_SIZE][BOARD_SIZE]);
void percolate(int board[BOARD_SIZE][BOARD_SIZE]);
int isPercolate(int board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    srand(time(NULL));

    int board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);
    printBoard(board);

    percolate(board);

    printBoard(board);

    return 0;
}

void initializeBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void printBoard(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void percolate(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j, k;
    Coordinate coord;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 1) {
                coord.x = i;
                coord.y = j;
            }
        }
    }

    int occupied = 1;

    for (k = 0; k < 10000; k++) {
        coord.x = rand() % BOARD_SIZE;
        coord.y = rand() % BOARD_SIZE;

        if (board[coord.x][coord.y] == 1 && isPercolate(board)) {
            board[coord.x][coord.y] = 0;
            occupied--;
        }

        if (occupied == 0) {
            break;
        }
    }
}

int isPercolate(int board[BOARD_SIZE][BOARD_SIZE]) {
    int i, j, k;

    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 1) {
                for (k = 0; k < 4; k++) {
                    if (board[i + (k << 1)][j + (k << 1)] == 1) {
                        return 0;
                    }
                }
            }
        }
    }

    return 1;
}