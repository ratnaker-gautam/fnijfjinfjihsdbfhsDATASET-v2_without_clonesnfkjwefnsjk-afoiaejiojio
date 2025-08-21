//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3  // Matrix size

// Function prototypes
void initializeMatrix(int matrix[SIZE][SIZE]);
void displayMatrix(int matrix[SIZE][SIZE]);
void addMatrices(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]);
void multiplyMatrices(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]);
void transposeMatrix(int matrix[SIZE][SIZE], int result[SIZE][SIZE]);

int main() {
    int matrixA[SIZE][SIZE];
    int matrixB[SIZE][SIZE];
    int result[SIZE][SIZE];
    int transpose[SIZE][SIZE];

    // Seeding the random number generator
    srand(time(NULL));

    printf("Initializing matrices A and B with random values:\n");

    // Initialize and display Matrix A
    initializeMatrix(matrixA);
    printf("Matrix A:\n");
    displayMatrix(matrixA);

    // Initialize and display Matrix B
    initializeMatrix(matrixB);
    printf("Matrix B:\n");
    displayMatrix(matrixB);

    // Add Matrices A and B
    addMatrices(matrixA, matrixB, result);
    printf("Result of Matrix A + Matrix B:\n");
    displayMatrix(result);

    // Multiply Matrices A and B
    multiplyMatrices(matrixA, matrixB, result);
    printf("Result of Matrix A * Matrix B:\n");
    displayMatrix(result);

    // Transpose Matrix A
    transposeMatrix(matrixA, transpose);
    printf("Transpose of Matrix A:\n");
    displayMatrix(transpose);

    // Transpose Matrix B
    transposeMatrix(matrixB, transpose);
    printf("Transpose of Matrix B:\n");
    displayMatrix(transpose);

    return 0;
}

void initializeMatrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % 10; // Random values between 0 and 9
        }
    }
}

void displayMatrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void addMatrices(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

void multiplyMatrices(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            result[i][j] = 0;  // Initialize result matrix cell
            for (int k = 0; k < SIZE; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void transposeMatrix(int matrix[SIZE][SIZE], int result[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}