//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define M 4
#define N 4

int main() {
    int i, j, k;
    int a[M][N] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };

    int b[M][N] = {
        {10, 20, 30, 40},
        {50, 60, 70, 80},
        {90, 100, 110, 120},
        {130, 140, 150, 160}
    };

    int c[M][N] = {0};

    // Matrix multiplication
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            for (k = 0; k < M; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    // Matrix addition
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            c[i][j] += a[i][j] + b[i][j];
        }
    }

    // Matrix power
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            for (k = 0; k < M; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    // Matrix inversion
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            c[i][j] = (a[i][j] * (M - 1)) / (b[i][j] * (N - 1));
        }
    }

    // Matrix determinant
    int determinant = 1;
    for (i = 0; i < M; i++) {
        determinant *= a[i][i];
    }

    printf("Matrix operations examples:\n");
    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }
    printf("Determinant: %d\n", determinant);

    return 0;
}