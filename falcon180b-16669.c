//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000000
#define M 10000

double a[N], b[N], c[N];

void init_array(double *array, int size) {
    int i;
    for (i = 0; i < size; i++) {
        array[i] = rand() / (double)RAND_MAX;
    }
}

void matrix_multiply(double *a, double *b, double *c, int m, int n, int p) {
    int i, j, k;
    for (i = 0; i < m; i++) {
        for (j = 0; j < p; j++) {
            c[i * p + j] = 0;
            for (k = 0; k < n; k++) {
                c[i * p + j] += a[i * n + k] * b[k * p + j];
            }
        }
    }
}

double get_time() {
    struct timespec t;
    clock_gettime(CLOCK_REALTIME, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}

int main() {
    int i;
    double start_time, end_time;

    init_array(a, N);
    init_array(b, M);
    init_array(c, N * M);

    start_time = get_time();
    matrix_multiply(a, b, c, N, M, M);
    end_time = get_time();

    printf("Time taken: %lf seconds\n", end_time - start_time);

    return 0;
}