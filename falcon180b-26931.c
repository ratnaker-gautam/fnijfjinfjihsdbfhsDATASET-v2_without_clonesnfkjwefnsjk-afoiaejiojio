//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

int board[N][N];
int top, bottom, left, right;

void initBoard() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = 0;
        }
    }
    top = 0;
    bottom = N - 1;
    left = 0;
    right = N - 1;
}

void drawBoard() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int checkBoundary(int x, int y) {
    if (x == 0 || x == N - 1 || y == 0 || y == N - 1) {
        return 1;
    }
    return 0;
}

int checkNeighbors(int x, int y) {
    int count = 0;
    if (board[x - 1][y] == 1) count++;
    if (board[x + 1][y] == 1) count++;
    if (board[x][y - 1] == 1) count++;
    if (board[x][y + 1] == 1) count++;
    return count;
}

void percolate() {
    int x, y, dir;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 1) {
                dir = rand() % 4;
                switch (dir) {
                    case 0:
                        x = i - 1;
                        y = j;
                        break;
                    case 1:
                        x = i + 1;
                        y = j;
                        break;
                    case 2:
                        x = i;
                        y = j - 1;
                        break;
                    case 3:
                        x = i;
                        y = j + 1;
                        break;
                }
                if (x >= 0 && x < N && y >= 0 && y < N && board[x][y] == 0) {
                    board[x][y] = 1;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    drawBoard();
    percolate();
    drawBoard();
    return 0;
}