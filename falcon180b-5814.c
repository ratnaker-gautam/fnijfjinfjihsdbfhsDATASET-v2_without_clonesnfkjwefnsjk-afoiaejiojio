//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 10
#define COL 10
#define MAX_DROP 500
#define DROP_RATE 0.5
#define DROP_SIZE 3

enum {
    EMPTY = 0,
    FULL = 1
};

void init(int board[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void draw(int board[ROW][COL]) {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (board[i][j] == FULL) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int board[ROW][COL], int x, int y) {
    int count = 0;
    if (board[x - 1][y] == FULL) {
        count++;
    }
    if (board[x + 1][y] == FULL) {
        count++;
    }
    if (board[x][y - 1] == FULL) {
        count++;
    }
    if (board[x][y + 1] == FULL) {
        count++;
    }
    return count;
}

void percolate(int board[ROW][COL]) {
    int x = rand() % ROW;
    int y = rand() % COL;
    if (board[x][y] == EMPTY) {
        board[x][y] = FULL;
    }
}

int main() {
    srand(time(NULL));
    int board[ROW][COL];
    init(board);
    int drops = 0;
    while (drops < MAX_DROP) {
        draw(board);
        printf("Drops: %d\n", drops);
        percolate(board);
        drops++;
    }
    return 0;
}