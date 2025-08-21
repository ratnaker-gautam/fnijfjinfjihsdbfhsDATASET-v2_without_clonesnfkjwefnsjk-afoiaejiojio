//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

#define SIZE 1000

void initializeMatrix(double matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = (double)rand() / RAND_MAX;
        }
    }
}

void printMatrix(double matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%.2f ", matrix[i][j]);
        }
        printf("\n");
    }
}

void multiplyMatrices(double firstMatrix[SIZE][SIZE], double secondMatrix[SIZE][SIZE], double resultMatrix[SIZE][SIZE]) {
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            resultMatrix[i][j] = 0;
            for (int k = 0; k < SIZE; k++) {
                resultMatrix[i][j] += firstMatrix[i][k] * secondMatrix[k][j];
            }
        }
    }
}

void transposeMatrix(double matrix[SIZE][SIZE], double transposed[SIZE][SIZE]) {
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            transposed[j][i] = matrix[i][j];
        }
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    double firstMatrix[SIZE][SIZE];
    double secondMatrix[SIZE][SIZE];
    double resultMatrix[SIZE][SIZE];
    double transposedMatrix[SIZE][SIZE];

    // Step 1: Initialize matrices
    initializeMatrix(firstMatrix);
    initializeMatrix(secondMatrix);

    // Step 2: Transpose second matrix
    transposeMatrix(secondMatrix, transposedMatrix);

    // Step 3: Multiply matrices
    clock_t start = clock();
    multiplyMatrices(firstMatrix, transposedMatrix, resultMatrix);
    clock_t end = clock();

    // Step 4: Print result and timing
    double cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Matrix multiplication completed in %f seconds.\n", cpu_time_used);
    
    // Uncomment this line to see the result matrix
    // printMatrix(resultMatrix);

    return 0;
}