//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000000
#define M 500
#define K 50

int A[N][M];
int B[M][K];
int C[N][K];

void init_A() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            A[i][j] = rand() % 10;
        }
    }
}

void init_B() {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < K; j++) {
            B[i][j] = rand() % 10;
        }
    }
}

void init_C() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < K; j++) {
            C[i][j] = 0;
        }
    }
}

void multiply_matrices(int **A, int **B, int **C, int n, int m, int k) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            for (int l = 0; l < m; l++) {
                C[i][j] += A[i][l] * B[l][j];
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_A();
    init_B();
    init_C();

    struct timespec start_time, end_time;
    clock_gettime(CLOCK_MONOTONIC, &start_time);

    multiply_matrices(A, B, C, N, M, K);

    clock_gettime(CLOCK_MONOTONIC, &end_time);
    long long int time_diff = (end_time.tv_sec - start_time.tv_sec) * 1000000000 + (end_time.tv_nsec - start_time.tv_nsec);
    double time_elapsed = time_diff / (double)1000000000;

    printf("Time elapsed: %lf seconds\n", time_elapsed);

    return 0;
}