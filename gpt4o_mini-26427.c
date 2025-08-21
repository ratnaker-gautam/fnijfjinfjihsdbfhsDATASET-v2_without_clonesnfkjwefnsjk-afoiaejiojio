//GPT-4o-mini DATASET v1.0 Category: Matrix operations ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIZE 3

// Function prototypes
void initializeMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]);
void displayMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]);
void addMatrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]);
void subtractMatrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]);
void multiplyMatrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]);

int main() {
    int matrixA[MATRIX_SIZE][MATRIX_SIZE];
    int matrixB[MATRIX_SIZE][MATRIX_SIZE];
    int resultAdd[MATRIX_SIZE][MATRIX_SIZE];
    int resultSubtract[MATRIX_SIZE][MATRIX_SIZE];
    int resultMultiply[MATRIX_SIZE][MATRIX_SIZE];

    srand(time(NULL));  // Seed for random number generation

    printf("Initializing matrices in the futuristic dimension...\n");
    
    initializeMatrix(matrixA);
    initializeMatrix(matrixB);
    
    printf("\nMatrix A:\n");
    displayMatrix(matrixA);
    
    printf("\nMatrix B:\n");
    displayMatrix(matrixB);
    
    // Matrix Addition
    addMatrices(matrixA, matrixB, resultAdd);
    printf("\nMatrix A + Matrix B:\n");
    displayMatrix(resultAdd);
    
    // Matrix Subtraction
    subtractMatrices(matrixA, matrixB, resultSubtract);
    printf("\nMatrix A - Matrix B:\n");
    displayMatrix(resultSubtract);
    
    // Matrix Multiplication
    multiplyMatrices(matrixA, matrixB, resultMultiply);
    printf("\nMatrix A * Matrix B:\n");
    displayMatrix(resultMultiply);

    return 0;
}

void initializeMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix[i][j] = rand() % 10;  // Random values from 0 to 9
        }
    }
}

void displayMatrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void subtractMatrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}

void multiplyMatrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = 0;  // Initializing the result matrix
            for (int k = 0; k < MATRIX_SIZE; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}