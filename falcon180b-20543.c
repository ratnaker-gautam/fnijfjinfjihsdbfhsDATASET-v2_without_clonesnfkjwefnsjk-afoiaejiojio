//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: multivariable
#include <stdio.h>
#include <math.h>
#define ROWS 5
#define COLS 5

int main() {
    int i, j, k;
    double A[ROWS][COLS];
    double B[ROWS][COLS];
    double C[ROWS][COLS];

    // Initialize matrices A, B, and C
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            A[i][j] = i + j;
            B[i][j] = i - j;
            C[i][j] = 0;
        }
    }

    // Print matrices A, B, and C
    printf("Matrix A:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%lf ", A[i][j]);
        }
        printf("\n");
    }

    printf("\nMatrix B:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%lf ", B[i][j]);
        }
        printf("\n");
    }

    printf("\nMatrix C:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%lf ", C[i][j]);
        }
        printf("\n");
    }

    // Perform matrix multiplication
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            for (k = 0; k < ROWS; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    // Print the result matrix C
    printf("\nResult matrix C:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%lf ", C[i][j]);
        }
        printf("\n");
    }

    return 0;
}