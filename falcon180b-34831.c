//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define N 200
#define M 100
#define T 10

int board[N][N];
int top[N];
int bottom[N];
int left[N];
int right[N];
int count;
int threshold;

void init(int x, int y) {
    board[x][y] = 1;
    top[x] = 1;
    bottom[x] = 1;
    left[y] = 1;
    right[y] = 1;
}

void percolate(int x, int y) {
    if (board[x][y] == 1) {
        count++;
        if (count >= threshold) {
            printf("Percolation at (%d, %d)\n", x, y);
        }
    }
}

void *runner(void *arg) {
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            percolate(i, j);
        }
    }
    return NULL;
}

int main() {
    int i, j;
    pthread_t thread_id[T];

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            init(i, j);
        }
    }

    printf("Enter the threshold: ");
    scanf("%d", &threshold);

    for (i = 0; i < T; i++) {
        pthread_create(&thread_id[i], NULL, runner, NULL);
    }

    for (i = 0; i < T; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}