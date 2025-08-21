//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define N 1000000
#define M 100000
#define K 1000

int main() {
    int i, j, k;
    double a[N][M], b[M][K], c[N][K];
    clock_t start, end;

    // Initialize matrices
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            a[i][j] = rand() % 100;
        }
    }
    for (i = 0; i < M; i++) {
        for (j = 0; j < K; j++) {
            b[i][j] = rand() % 100;
        }
    }

    // Start timer
    start = clock();

    // Matrix multiplication
    for (i = 0; i < N; i++) {
        for (j = 0; j < K; j++) {
            for (k = 0; k < M; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    // Stop timer
    end = clock();

    // Print result
    printf("Result:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < K; j++) {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    // Calculate time taken
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken: %lf seconds\n", time_taken);

    return 0;
}