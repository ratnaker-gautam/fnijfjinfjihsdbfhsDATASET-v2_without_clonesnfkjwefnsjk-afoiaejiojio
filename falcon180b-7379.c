//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 100

int board[N][N];
void initBoard() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }
}

void drawBoard() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int checkNeighbors(int x, int y) {
    int count = 0;
    if (x > 0 && board[x - 1][y] == 1) {
        count++;
    }
    if (x < N - 1 && board[x + 1][y] == 1) {
        count++;
    }
    if (y > 0 && board[x][y - 1] == 1) {
        count++;
    }
    if (y < N - 1 && board[x][y + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int x, int y) {
    board[x][y] = 1;
    if (x > 0 && board[x - 1][y] == 0) {
        percolate(x - 1, y);
    }
    if (x < N - 1 && board[x + 1][y] == 0) {
        percolate(x + 1, y);
    }
    if (y > 0 && board[x][y - 1] == 0) {
        percolate(x, y - 1);
    }
    if (y < N - 1 && board[x][y + 1] == 0) {
        percolate(x, y + 1);
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (rand() % 2 == 1) {
                percolate(i, j);
            }
        }
    }
    drawBoard();
    return 0;
}