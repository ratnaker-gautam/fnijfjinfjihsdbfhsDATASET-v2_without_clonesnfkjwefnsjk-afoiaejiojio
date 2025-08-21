//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 10
#define M 10

int main() {
    int i, j;
    double a[N][M];
    double b[N][M];
    double c[N][M];

    // Initialize matrices a and b with random values
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            a[i][j] = rand() % 100;
            b[i][j] = rand() % 100;
        }
    }

    // Print matrices a and b
    printf("Matrix a:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%lf ", a[i][j]);
        }
        printf("\n");
    }

    printf("\nMatrix b:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%lf ", b[i][j]);
        }
        printf("\n");
    }

    // Multiply matrices a and b to get c
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            c[i][j] = 0;
            for (int k = 0; k < M; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    // Print matrix c
    printf("\nMatrix c (result of matrix multiplication):\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            printf("%lf ", c[i][j]);
        }
        printf("\n");
    }

    return 0;
}