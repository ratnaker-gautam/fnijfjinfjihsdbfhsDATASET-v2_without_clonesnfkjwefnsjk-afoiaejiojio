//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 40
#define BOARD_SIZE ROWS * COLS
#define NEIGHBOR_COUNT 8

typedef struct {
    int x;
    int y;
} Point;

typedef enum {
    DEAD = 0,
    ALIVE = 1
} CellState;

CellState board[BOARD_SIZE];

void initializeBoard() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i * COLS + j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void countNeighbors(int x, int y, int* count) {
    int neighbors = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + ROWS) % ROWS;
            int ny = (y + j + COLS) % COLS;
            if (board[(nx * COLS) + ny] == ALIVE) {
                neighbors++;
            }
        }
    }
    *count = neighbors;
}

void updateBoard() {
    int changes = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        int count = 0;
        countNeighbors(i / COLS, i % COLS, &count);
        if (board[i] == ALIVE && count < 2) {
            board[i] = DEAD;
            changes++;
        } else if (board[i] == DEAD && count == 3) {
            board[i] = ALIVE;
            changes++;
        }
    }
    if (changes == 0) {
        printf("No more changes. Game over.\n");
        exit(0);
    }
}

int main() {
    initializeBoard();
    while (1) {
        printBoard();
        updateBoard();
    }
    return 0;
}