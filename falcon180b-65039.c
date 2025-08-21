//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define ALIVE 1
#define DEAD 0

int board[SIZE][SIZE];
int countNeighbors(int x, int y);

int main() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    return 0;
}

int countNeighbors(int x, int y) {
    int count = 0;
    if (board[x - 1][y - 1] == ALIVE) {
        count++;
    }
    if (board[x + 1][y - 1] == ALIVE) {
        count++;
    }
    if (board[x - 1][y + 1] == ALIVE) {
        count++;
    }
    if (board[x + 1][y + 1] == ALIVE) {
        count++;
    }
    if (board[x - 1][y] == ALIVE) {
        count++;
    }
    if (board[x + 1][y] == ALIVE) {
        count++;
    }
    if (board[x][y - 1] == ALIVE) {
        count++;
    }
    if (board[x][y + 1] == ALIVE) {
        count++;
    }
    return count;
}