//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000
#define M 1000

int A[N], B[N], C[N];

void init(int n) {
    for (int i = 0; i < n; i++) {
        A[i] = rand() % 10;
        B[i] = rand() % 10;
    }
}

void add(int n) {
    for (int i = 0; i < n; i++) {
        C[i] = A[i] + B[i];
    }
}

void multiply(int n) {
    for (int i = 0; i < n; i++) {
        C[i] = A[i] * B[i];
    }
}

int main() {
    srand(time(NULL));
    init(N);

    int num_threads = 4;
    pthread_t threads[num_threads];

    int chunk_size = N / num_threads;

    for (int i = 0; i < num_threads; i++) {
        int start = i * chunk_size;
        int end = (i == num_threads - 1)? N : (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, (void *)add, (void *)&start);
        pthread_create(&threads[i], NULL, (void *)multiply, (void *)&start);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < N; i++) {
        if (C[i]!= A[i] + B[i]) {
            printf("Error: addition result is incorrect at index %d\n", i);
        }
        if (C[i]!= A[i] * B[i]) {
            printf("Error: multiplication result is incorrect at index %d\n", i);
        }
    }

    return 0;
}