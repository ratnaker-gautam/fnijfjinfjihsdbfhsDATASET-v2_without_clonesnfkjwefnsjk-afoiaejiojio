//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of nodes
#define M 100 // number of iterations

int board[N][N]; // the board
int top, bottom; // top and bottom boundaries
int left, right; // left and right boundaries

void init() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            board[i][j] = rand() % 2; // initialize random values
        }
    }
    top = 0;
    bottom = N - 1;
    left = 0;
    right = N - 1;
}

void display() {
    for (int i = top; i <= bottom; i++) {
        for (int j = left; j <= right; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int i, int j) {
    int count = 0;
    if (i > top) {
        count++;
    }
    if (i < bottom) {
        count++;
    }
    if (j > left) {
        count++;
    }
    if (j < right) {
        count++;
    }
    return count;
}

void percolate() {
    for (int i = top; i <= bottom; i++) {
        for (int j = left; j <= right; j++) {
            int count = count_neighbors(i, j);
            if (board[i][j] == 1 && count == 0) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && count >= 2) {
                board[i][j] = 1;
            }
        }
    }
}

int main() {
    init();
    display();
    for (int i = 0; i < M; i++) {
        percolate();
        display();
    }
    return 0;
}