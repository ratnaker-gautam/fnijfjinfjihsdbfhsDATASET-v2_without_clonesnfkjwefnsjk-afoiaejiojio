//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define M 100
#define N 100

// Matrix operations
void matrix_add(double *A, double *B, double *C, int m, int n) {
    int i, j;
    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            C[i * n + j] = A[i * n + j] + B[i * n + j];
        }
    }
}

void matrix_subtract(double *A, double *B, double *C, int m, int n) {
    int i, j;
    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            C[i * n + j] = A[i * n + j] - B[i * n + j];
        }
    }
}

void matrix_multiply(double *A, double *B, double *C, int m, int n) {
    int i, j;
    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            double sum = 0;
            for (int k = 0; k < n; k++) {
                sum += A[i * n + k] * B[k * m + j];
            }
            C[i * n + j] = sum;
        }
    }
}

void matrix_transpose(double *A, double *B, int m, int n) {
    int i, j;
    for (i = 0; i < m; i++) {
        for (j = 0; j < n; j++) {
            B[i * n + j] = A[j * m + i];
        }
    }
}

int main() {
    double A[M][N] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    double B[M][N] = {
        {10, 20, 30},
        {40, 50, 60},
        {70, 80, 90}
    };

    double C[M][N] = {0};

    matrix_add(A, B, C, M, N);
    matrix_subtract(A, B, C, M, N);
    matrix_multiply(A, B, C, M, N);
    matrix_transpose(A, C, M, N);

    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            printf("%.2f ", C[i * N + j]);
        }
        printf("\n");
    }

    return 0;
}