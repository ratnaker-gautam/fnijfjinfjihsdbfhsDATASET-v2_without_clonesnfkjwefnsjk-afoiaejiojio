//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 10
#define M 5

int board[N][M];
int top[N];
int bottom[N];
int left[N];
int right[N];
int count = 0;

void initBoard() {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            board[i][j] = 0;
        }
    }
}

void createBarrier(int row) {
    int i;
    top[row] = 1;
    bottom[row] = 1;
    left[row] = 1;
    right[row] = 1;
    for (i = 0; i < M; i++) {
        board[row][i] = 1;
    }
}

void removeBarrier(int row) {
    int i;
    top[row] = 0;
    bottom[row] = 0;
    left[row] = 0;
    right[row] = 0;
    for (i = 0; i < M; i++) {
        board[row][i] = 0;
    }
}

void checkAndRemove(int row, int col) {
    int i;
    if (row >= 0 && row < N && col >= 0 && col < M && board[row][col] == 1) {
        removeBarrier(row);
        count++;
    }
}

void *percolate(void *arg) {
    int id = *(int *) arg;
    int row = id / M;
    int col = id % M;
    checkAndRemove(row, col);
    pthread_exit(0);
}

int main() {
    int i, j;
    pthread_t threads[N * M];
    initBoard();
    for (i = 0; i < N; i++) {
        createBarrier(i);
    }
    for (i = 0; i < N * M; i++) {
        pthread_create(&threads[i], NULL, percolate, (void *) i);
    }
    for (i = 0; i < N * M; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Total number of barriers removed: %d\n", count);
    return 0;
}