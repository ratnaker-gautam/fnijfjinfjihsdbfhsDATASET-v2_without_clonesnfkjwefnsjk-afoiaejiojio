//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 3

int a[N][N] = {
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 9}
};

int b[N][N] = {
    {9, 8, 7},
    {6, 5, 4},
    {3, 2, 1}
};

int c[N][N];

void *matrix_multiplication(void *arg) {
    int i, j, k;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            for (k = 0; k < N; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

int main() {
    int i, j;
    pthread_t thread_id;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            a[i][j] = rand() % 10;
            b[i][j] = rand() % 10;
        }
    }

    pthread_create(&thread_id, NULL, matrix_multiplication, NULL);

    pthread_join(thread_id, NULL);

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    return 0;
}