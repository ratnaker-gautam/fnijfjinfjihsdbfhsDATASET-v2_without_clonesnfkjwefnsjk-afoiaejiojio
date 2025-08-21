//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 100000
#define M 1000

struct point {
    double x;
    double y;
};

void init_arrays(struct point arr[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            arr[i][j].x = (double)i / N;
            arr[i][j].y = (double)j / M;
        }
    }
}

void matrix_mult(struct point arr1[N][M], struct point arr2[N][M], struct point res[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            double sum = 0;
            for (int k = 0; k < M; k++) {
                sum += arr1[i][k].x * arr2[k][j].x;
            }
            res[i][j].x = sum;
            sum = 0;
            for (int k = 0; k < M; k++) {
                sum += arr1[i][k].y * arr2[k][j].y;
            }
            res[i][j].y = sum;
        }
    }
}

void benchmark(struct point arr1[N][M], struct point arr2[N][M], int n) {
    struct timeval start, end;
    double elapsed_time;

    gettimeofday(&start, NULL);
    for (int i = 0; i < n; i++) {
        matrix_mult(arr1, arr2, NULL);
    }
    gettimeofday(&end, NULL);
    elapsed_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000;

    printf("Benchmark completed in %f seconds\n", elapsed_time);
}

int main() {
    struct point arr1[N][M] = {{0}};
    struct point arr2[N][M] = {{0}};
    struct point res[N][M] = {{0}};

    srand(time(NULL));

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            arr1[i][j].x = (double)rand() / RAND_MAX;
            arr1[i][j].y = (double)rand() / RAND_MAX;
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            arr2[i][j].x = (double)rand() / RAND_MAX;
            arr2[i][j].y = (double)rand() / RAND_MAX;
        }
    }

    benchmark(arr1, arr2, 10000);

    return 0;
}