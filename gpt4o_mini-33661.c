//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random matrix of size n x n
void generateRandomMatrix(int n, int matrix[n][n]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix[i][j] = rand() % 100; // Random numbers between 0 and 99
        }
    }
}

// Function to print the matrix
void printMatrix(int n, int matrix[n][n]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%2d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to multiply two matrices
void multiplyMatrices(int n, int a[n][n], int b[n][n], int result[n][n]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            result[i][j] = 0; // Initialize result matrix element
            for (int k = 0; k < n; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// Function to benchmark matrix multiplication
void benchmarkMatrixMultiplication(int n) {
    int a[n][n], b[n][n], result[n][n];

    // Generate random matrices
    generateRandomMatrix(n, a);
    generateRandomMatrix(n, b);

    // Unoptimized multiplication
    clock_t start = clock();
    multiplyMatrices(n, a, b, result);
    clock_t end = clock();

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Matrix multiplication of size %d x %d took %f seconds to execute.\n", n, n, time_spent);
}

int main() {
    // Set the seed for random number generation
    srand(time(NULL));

    int matrixSizes[] = {100, 200, 300}; // Different sizes for benchmarking
    int numSizes = sizeof(matrixSizes) / sizeof(matrixSizes[0]);

    printf("Benchmarking Matrix Multiplication:\n");
    
    for (int i = 0; i < numSizes; i++) {
        int size = matrixSizes[i];
        printf("\nStarting benchmark for size: %d\n", size);
        benchmarkMatrixMultiplication(size);
    }

    return 0;
}