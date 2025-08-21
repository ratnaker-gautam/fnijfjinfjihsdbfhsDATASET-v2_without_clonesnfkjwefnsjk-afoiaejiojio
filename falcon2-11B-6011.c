//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 100
#define ALIVE_VALUE 1
#define DEAD_VALUE 0

int board[BOARD_SIZE][BOARD_SIZE];
int numNeighbors(int x, int y) {
    int count = 0;
    if (x > 0 && y > 0) {
        if (board[x - 1][y - 1] == ALIVE_VALUE) {
            count++;
        }
    }
    if (x > 0) {
        if (board[x - 1][y] == ALIVE_VALUE) {
            count++;
        }
    }
    if (x > 0 && y < BOARD_SIZE - 1) {
        if (board[x - 1][y + 1] == ALIVE_VALUE) {
            count++;
        }
    }
    if (y > 0) {
        if (board[x][y - 1] == ALIVE_VALUE) {
            count++;
        }
    }
    if (x < BOARD_SIZE - 1) {
        if (board[x + 1][y] == ALIVE_VALUE) {
            count++;
        }
    }
    if (x < BOARD_SIZE - 1 && y < BOARD_SIZE - 1) {
        if (board[x + 1][y + 1] == ALIVE_VALUE) {
            count++;
        }
    }
    if (x < BOARD_SIZE - 1 && y > 0) {
        if (board[x + 1][y - 1] == ALIVE_VALUE) {
            count++;
        }
    }
    return count;
}

void updateBoard(int x, int y) {
    int neighbors = numNeighbors(x, y);
    if (board[x][y] == ALIVE_VALUE) {
        if (neighbors < 2 || neighbors > 3) {
            board[x][y] = DEAD_VALUE;
        }
    } else {
        if (neighbors == 3) {
            board[x][y] = ALIVE_VALUE;
        }
    }
}

void printBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = (rand() % 2) == 0? ALIVE_VALUE : DEAD_VALUE;
        }
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            updateBoard(i, j);
        }
    }
    printf("Initial state:\n");
    printBoard();
    for (int i = 0; i < 10; i++) {
        printf("\nGeneration %d:\n", i + 1);
        printBoard();
        for (int j = 0; j < BOARD_SIZE; j++) {
            for (int k = 0; k < BOARD_SIZE; k++) {
                updateBoard(j, k);
            }
        }
    }
    return 0;
}