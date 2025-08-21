//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 10000000
#define M 100000

int main() {
    int i, j;
    double a[N], b[N], c[N], d[N];
    double *p1, *p2, *p3, *p4;
    double sum = 0.0;

    // Initialize arrays
    for (i = 0; i < N; i++) {
        a[i] = rand() % 1000;
        b[i] = rand() % 1000;
    }

    // Allocate memory for pointers
    p1 = (double *) malloc(N * sizeof(double));
    p2 = (double *) malloc(N * sizeof(double));
    p3 = (double *) malloc(N * sizeof(double));
    p4 = (double *) malloc(N * sizeof(double));

    // Initialize pointers
    for (i = 0; i < N; i++) {
        p1[i] = a[i];
        p2[i] = b[i];
    }

    // Start timer
    clock_t start_time = clock();

    // Multiply arrays
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            c[j] = p1[j] * p2[j];
            d[j] = p3[j] * p4[j];
            sum += c[j] + d[j];
        }
    }

    // Stop timer
    clock_t end_time = clock();
    double time_spent = ((double) (end_time - start_time)) / CLOCKS_PER_SEC;

    // Print results
    printf("Multiplication of two %d-length arrays took %.6f seconds.\n", N, time_spent);

    // Free memory
    free(p1);
    free(p2);
    free(p3);
    free(p4);

    return 0;
}