//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 40
#define NEIGHBORS 8

char board[SIZE][SIZE];
int count = 0;
int x, y;

void initBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = '.';
        }
    }
}

void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void checkSurrounding(int i, int j) {
    int liveNeighbors = 0;
    for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
            if ((k == 0 && l == 0) || (k == -1 && i == 0) || (k == 1 && i == SIZE - 1) || (l == -1 && j == 0) || (l == 1 && j == SIZE - 1))
                continue;
            if ((i + k >= 0 && i + k < SIZE) && (j + l >= 0 && j + l < SIZE)) {
                if (board[i + k][j + l] == '*')
                    liveNeighbors++;
            }
        }
    }
    if (liveNeighbors == 2 || liveNeighbors == 3)
        board[i][j] = '*';
    else
        board[i][j] = '.';
}

void gameOfLife() {
    srand(time(NULL));
    initBoard();
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 2 == 1)
                board[i][j] = '*';
        }
    }
    while (1) {
        printBoard();
        count++;
        if (count % 10 == 0) {
            for (int i = 0; i < SIZE; i++) {
                for (int j = 0; j < SIZE; j++) {
                    checkSurrounding(i, j);
                }
            }
        }
        usleep(100000);
    }
}

int main() {
    gameOfLife();
    return 0;
}