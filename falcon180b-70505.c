//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 1000
#define RANDOM_SEED (unsigned int)time(0)

void init(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board(int board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int board[SIZE][SIZE], int x, int y) {
    int count = 0;
    if (x > 0 && board[x-1][y] == 1) count++;
    if (x < SIZE-1 && board[x+1][y] == 1) count++;
    if (y > 0 && board[x][y-1] == 1) count++;
    if (y < SIZE-1 && board[x][y+1] == 1) count++;
    return count;
}

int percolate(int board[SIZE][SIZE], int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE) return 0;
    if (board[x][y] == 1) {
        board[x][y] = 0;
        return 1;
    }
    return 0;
}

int main() {
    srand(RANDOM_SEED);
    int board[SIZE][SIZE];
    init(board);

    int drops = 0;
    while (drops < DROPS) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (percolate(board, x, y)) {
            drops++;
            printf("Drop %d at (%d, %d)\n", drops, x, y);
        }
    }

    print_board(board);
    return 0;
}