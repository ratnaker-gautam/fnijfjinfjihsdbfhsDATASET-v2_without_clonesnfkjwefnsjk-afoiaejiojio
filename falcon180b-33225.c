//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

int board[N][N];
int count = 0;

void initBoard() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }
}

void percolate() {
    int x, y;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                count++;
                board[i][j] = 1;
            }
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                x = rand() % 3 - 1 + i;
                y = rand() % 3 - 1 + j;
                if (x >= 0 && x < N && y >= 0 && y < N && board[x][y] == 0) {
                    board[x][y] = 1;
                }
            }
        }
    }
}

void printBoard() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    percolate();
    printBoard();
    printf("Percolation count: %d\n", count);
    return 0;
}