//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBOR_DISTANCE 1

typedef struct {
    int x;
    int y;
} Point;

void initBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

int countNeighbors(int board[ROWS][COLS], Point p) {
    int count = 0;
    for (int i = p.x - NEIGHBOR_DISTANCE; i <= p.x + NEIGHBOR_DISTANCE; i++) {
        for (int j = p.y - NEIGHBOR_DISTANCE; j <= p.y + NEIGHBOR_DISTANCE; j++) {
            if (i >= 0 && i < ROWS && j >= 0 && j < COLS) {
                count += board[i][j];
            }
        }
    }
    return count;
}

void printBoard(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int board[ROWS][COLS];
    initBoard(board);

    while (1) {
        system("clear");
        printBoard(board);
        printf("\nPress any key to continue...\n");
        getchar();
    }

    return 0;
}