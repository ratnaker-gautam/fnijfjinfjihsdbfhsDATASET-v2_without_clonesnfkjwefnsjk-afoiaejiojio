//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10

int main() {
    int i, j;
    int A[N][M], B[N][M], C[N][M];
    int sum = 0;
    int count = 0;

    // initialize matrices A and B
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            A[i][j] = rand() % 100;
            B[i][j] = rand() % 100;
        }
    }

    // display matrices A and B
    printf("Matrix A:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", A[i][j]);
        }
        printf("\n");
    }

    printf("\nMatrix B:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", B[i][j]);
        }
        printf("\n");
    }

    // calculate sum of A and B
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            C[i][j] = A[i][j] + B[i][j];
            sum += C[i][j];
        }
    }

    // display matrix C
    printf("\nMatrix C:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    // calculate average of C
    double avg = (double)sum / (N * M);
    printf("\nAverage of C: %.2f\n", avg);

    return 0;
}