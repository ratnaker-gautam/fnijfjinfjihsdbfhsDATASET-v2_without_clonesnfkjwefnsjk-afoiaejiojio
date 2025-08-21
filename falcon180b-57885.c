//Falcon-180B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX 100
#define N 3
#define M 4

int board[MAX];
int top = -1;
int moves = 0;
int completed = 0;
int n_disks = N;

void initBoard() {
    int i;
    for (i = 0; i < MAX; i++) {
        board[i] = -1;
    }
}

void printBoard() {
    int i;
    for (i = 0; i <= top; i++) {
        printf("%d ", board[i]);
    }
    printf("\n");
}

void moveDisk(int from, int to) {
    if (from >= 0) {
        board[to] = board[from];
        board[from] = -1;
    }
    else {
        board[to] = -1;
    }
    top++;
    moves++;
}

void hanoi(int n, int from, int to, int aux) {
    if (n == 1) {
        moveDisk(from, to);
        return;
    }
    hanoi(n - 1, from, aux, to);
    moveDisk(from, to);
    hanoi(n - 1, aux, to, from);
}

void* threadFunc(void* arg) {
    int i;
    for (i = 0; i < 5; i++) {
        sleep(1);
        printf("Thread %d is running\n", (int)arg);
    }
    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[N];
    srand(time(NULL));
    initBoard();
    hanoi(n_disks, 0, 2, 1);
    printBoard();
    printf("Total moves: %d\n", moves);
    printf("Completed in %d moves\n", completed);
    for (i = 0; i < N; i++) {
        pthread_create(&threads[i], NULL, threadFunc, (void*)i);
    }
    for (i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}