//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000

void matrix_multiply(int **A, int **B, int **C, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main() {
    int **A = (int **)calloc(N, sizeof(int *));
    int **B = (int **)calloc(N, sizeof(int *));
    int **C = (int **)calloc(N, sizeof(int *));

    for (int i = 0; i < N; i++) {
        A[i] = (int *)calloc(N, sizeof(int));
        B[i] = (int *)calloc(N, sizeof(int));
        C[i] = (int *)calloc(N, sizeof(int));

        for (int j = 0; j < N; j++) {
            A[i][j] = j + i;
            B[i][j] = j + i;
            C[i][j] = 0;
        }
    }

    clock_t start = clock();
    matrix_multiply(A, B, C, N);
    clock_t end = clock();

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (C[i][j] != (i * N + j) * (j * N + i)) {
                printf("Error: incorrect result\n");
                free_matrix(A, N);
                free_matrix(B, N);
                free_matrix(C, N);
                return 1;
            }
        }
    }

    printf("Matrix multiplication completed successfully. Time taken: %f seconds\n",
           (float)(end - start) / CLOCKS_PER_SEC);

    free_matrix(A, N);
    free_matrix(B, N);
    free_matrix(C, N);

    return 0;
}

void free_matrix(int **matrix, int n) {
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}