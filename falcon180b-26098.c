//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

int board[N][N];
int top[N];
int bottom[N];
int left[N];
int right[N];

void initBoard() {
    int i, j;
    for (i = 0; i < N; i++) {
        top[i] = -1;
        bottom[i] = -1;
        left[i] = -1;
        right[i] = -1;
    }
}

void addEdge(int x, int y) {
    if (x > 0 && board[x-1][y] == 0) {
        top[x] = y;
        bottom[x-1] = y;
    }
    if (x < N-1 && board[x+1][y] == 0) {
        top[x+1] = y;
        bottom[x] = y;
    }
    if (y > 0 && board[x][y-1] == 0) {
        left[x] = y;
        right[x] = y-1;
    }
    if (y < N-1 && board[x][y+1] == 0) {
        left[x] = y;
        right[x] = y+1;
    }
}

void percolate(int x, int y) {
    int i, j;
    if (top[x]!= -1) {
        board[x][top[x]] = 1;
        percolate(x, top[x]);
    }
    if (bottom[x]!= -1) {
        board[x][bottom[x]] = 1;
        percolate(x, bottom[x]);
    }
    if (left[x]!= -1) {
        board[x][left[x]] = 1;
        percolate(x, left[x]);
    }
    if (right[x]!= -1) {
        board[x][right[x]] = 1;
        percolate(x, right[x]);
    }
}

int main() {
    int i, j;
    srand(time(0));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            board[i][j] = rand() % 2;
        }
    }
    initBoard();
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                addEdge(i, j);
            }
        }
    }
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 0 && top[i]!= -1 && bottom[i]!= -1 && left[i]!= -1 && right[i]!= -1) {
                percolate(i, j);
            }
        }
    }
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}