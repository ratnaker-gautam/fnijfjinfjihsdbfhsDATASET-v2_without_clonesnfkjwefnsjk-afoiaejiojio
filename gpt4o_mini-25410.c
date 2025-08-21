//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 512  // Size of the matrices

void fillMatrix(int matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            matrix[i][j] = rand() % 10;  // Fill with random numbers between 0 and 9
        }
    }
}

void printMatrix(int matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void multiplyMatrices(int mat1[N][N], int mat2[N][N], int result[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = 0; // Initialize the result matrix
            for (int k = 0; k < N; k++) {
                result[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }
}

void multiplyMatricesUnrolled(int mat1[N][N], int mat2[N][N], int result[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = 0; // Initialize the result matrix
            for (int k = 0; k < N; k+=4) {
                result[i][j] += mat1[i][k] * mat2[k][j];
                result[i][j] += mat1[i][k+1] * mat2[k+1][j];
                result[i][j] += mat1[i][k+2] * mat2[k+2][j];
                result[i][j] += mat1[i][k+3] * mat2[k+3][j];
            }
        }
    }
}

int main() {
    int mat1[N][N], mat2[N][N], result[N][N];
    srand(time(0));  // Seed random number generator

    // Fill matrices with random values
    fillMatrix(mat1);
    fillMatrix(mat2);

    // Uncomment to print the matrices
    // printf("Matrix 1:\n");
    // printMatrix(mat1);
    // printf("Matrix 2:\n");
    // printMatrix(mat2);

    clock_t start, end;

    // Measure time taken for regular multiplication
    start = clock();
    multiplyMatrices(mat1, mat2, result);
    end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken for regular multiplication: %f seconds\n", time_taken);

    // Measure time taken for unrolled multiplication
    start = clock();
    multiplyMatricesUnrolled(mat1, mat2, result);
    end = clock();
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken for unrolled multiplication: %f seconds\n", time_taken);

    return 0;
}