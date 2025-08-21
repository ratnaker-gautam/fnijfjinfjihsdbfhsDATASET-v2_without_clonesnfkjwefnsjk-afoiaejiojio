//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000
#define MAX_THREADS 4

int A[N];
int B[N];
int C[N];

void init(int n) {
    for (int i = 0; i < n; i++) {
        A[i] = rand() % 100;
        B[i] = rand() % 100;
    }
}

void matrix_multiply(int start, int end) {
    for (int i = start; i < end; i++) {
        int sum = 0;
        for (int j = 0; j < N; j++) {
            sum += A[i] * B[j];
        }
        C[i] = sum;
    }
}

void *thread_func(void *arg) {
    int start = *(int *) arg;
    int end = start + N / MAX_THREADS;

    matrix_multiply(start, end);

    return NULL;
}

int main() {
    srand(time(NULL));
    init(N);

    pthread_t threads[MAX_THREADS];
    int thread_args[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_args[i] = i * N / MAX_THREADS;
        pthread_create(&threads[i], NULL, thread_func, &thread_args[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < N; i++) {
        printf("%d ", C[i]);
    }

    return 0;
}