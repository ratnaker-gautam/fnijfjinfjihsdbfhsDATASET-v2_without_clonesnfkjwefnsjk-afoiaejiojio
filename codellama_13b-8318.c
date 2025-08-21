//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: careful
// Example program for matrix operations
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define matrix dimensions
#define M 3
#define N 3

// Define matrix data type
typedef double matrix[M][N];

// Function to initialize a matrix
void initMatrix(matrix m) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            m[i][j] = (double)rand() / RAND_MAX;
        }
    }
}

// Function to print a matrix
void printMatrix(matrix m) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            printf("%f ", m[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void addMatrices(matrix a, matrix b, matrix c) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            c[i][j] = a[i][j] + b[i][j];
        }
    }
}

// Function to subtract two matrices
void subtractMatrices(matrix a, matrix b, matrix c) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            c[i][j] = a[i][j] - b[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrices(matrix a, matrix b, matrix c) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            c[i][j] = 0;
            for (int k = 0; k < N; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void transposeMatrix(matrix a, matrix b) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            b[j][i] = a[i][j];
        }
    }
}

int main() {
    // Initialize two matrices
    matrix a, b, c;
    initMatrix(a);
    initMatrix(b);

    // Print the matrices
    printf("Matrix A:\n");
    printMatrix(a);
    printf("\nMatrix B:\n");
    printMatrix(b);

    // Add the matrices
    addMatrices(a, b, c);
    printf("\nMatrix C (A + B):\n");
    printMatrix(c);

    // Subtract the matrices
    subtractMatrices(a, b, c);
    printf("\nMatrix C (A - B):\n");
    printMatrix(c);

    // Multiply the matrices
    multiplyMatrices(a, b, c);
    printf("\nMatrix C (A * B):\n");
    printMatrix(c);

    // Transpose the matrices
    transposeMatrix(a, b);
    printf("\nMatrix B (Transposed):\n");
    printMatrix(b);

    return 0;
}