//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MATRIX_SIZE 5
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

void generateMatrix(double matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            // Fill the matrix with random values between 1 and 10
            matrix[i][j] = (double)(rand() % 1001) / 100.0 + 1.0;
        }
    }
}

void printMatrix(double matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    printf("Matrix:\n");
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%6.2f ", matrix[i][j]);
        }
        printf("\n");
    }
}

void multiplyMatrices(double a[MATRIX_SIZE][MATRIX_SIZE], double b[MATRIX_SIZE][MATRIX_SIZE], double result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = 0; // Initialize the result matrix
            for (int k = 0; k < MATRIX_SIZE; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

double calculateDeterminant(double matrix[MATRIX_SIZE][MATRIX_SIZE], int size) {
    double determinant = 0.0;
    if (size == 1) {
        return matrix[0][0];
    } else if (size == 2) {
        return matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
    } else {
        for (int x = 0; x < size; x++) {
            double subMatrix[MATRIX_SIZE][MATRIX_SIZE];
            for (int i = 1; i < size; i++) {
                int subCol = 0;
                for (int j = 0; j < size; j++) {
                    if (j != x) {
                        subMatrix[i-1][subCol] = matrix[i][j];
                        subCol++;
                    }
                }
            }
            determinant += matrix[0][x] * calculateDeterminant(subMatrix, size - 1) * (x % 2 == 0 ? 1 : -1);
        }
    }
    return determinant;
}

double calculateFrobeniusNorm(double matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    double sum = 0.0;
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            sum += matrix[i][j] * matrix[i][j];
        }
    }
    return sqrt(sum);
}

void matrixOperationsExample() {
    double A[MATRIX_SIZE][MATRIX_SIZE];
    double B[MATRIX_SIZE][MATRIX_SIZE];
    double result[MATRIX_SIZE][MATRIX_SIZE];

    generateMatrix(A);
    generateMatrix(B);
    
    printf("Matrix A:\n");
    printMatrix(A);
    
    printf("Matrix B:\n");
    printMatrix(B);

    multiplyMatrices(A, B, result);
    
    printf("Matrix A * B:\n");
    printMatrix(result);
    
    double detA = calculateDeterminant(A, MATRIX_SIZE);
    double detB = calculateDeterminant(B, MATRIX_SIZE);
    
    printf("Determinant of A: %6.2f\n", detA);
    printf("Determinant of B: %6.2f\n", detB);
    
    double normA = calculateFrobeniusNorm(A);
    double normB = calculateFrobeniusNorm(B);
    
    printf("Frobenius Norm of A: %6.2f\n", normA);
    printf("Frobenius Norm of B: %6.2f\n", normB);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    matrixOperationsExample();
    return 0;
}