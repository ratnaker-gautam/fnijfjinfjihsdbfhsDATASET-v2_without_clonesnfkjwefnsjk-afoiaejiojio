//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: Claude Shannon
// An exploration of matrix operations in C, inspired by Claude Shannon's groundbreaking work

// Import necessary headers
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the size of the matrix
#define N 4

// Define the data type for the matrix
typedef double Matrix[N][N];

// Initialize the matrix with random values
void initializeMatrix(Matrix m) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            // Generate a random number between 0 and 1
            m[i][j] = (double)rand() / RAND_MAX;
        }
    }
}

// Print the matrix
void printMatrix(Matrix m) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            // Print the element with 4 decimal places
            printf("%.4f ", m[i][j]);
        }
        printf("\n");
    }
}

// Add two matrices
void addMatrices(Matrix m1, Matrix m2, Matrix result) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = m1[i][j] + m2[i][j];
        }
    }
}

// Subtract two matrices
void subtractMatrices(Matrix m1, Matrix m2, Matrix result) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = m1[i][j] - m2[i][j];
        }
    }
}

// Multiply two matrices
void multiplyMatrices(Matrix m1, Matrix m2, Matrix result) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int k = 0; k < N; k++) {
                result[i][j] += m1[i][k] * m2[k][j];
            }
        }
    }
}

// Calculate the determinant of a matrix
double determinant(Matrix m) {
    if (N != 2) {
        printf("Error: Determinant can only be calculated for 2x2 matrices.\n");
        return NAN;
    }

    return (m[0][0] * m[1][1]) - (m[0][1] * m[1][0]);
}

// Calculate the inverse of a matrix
int inverseMatrix(Matrix m, Matrix result) {
    if (N != 2) {
        printf("Error: Inverse can only be calculated for 2x2 matrices.\n");
        return -1;
    }

    double det = determinant(m);
    if (det == 0) {
        printf("Error: Matrix is not invertible.\n");
        return -1;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            result[i][j] = m[j][i] / det;
        }
    }

    return 0;
}

// Main function
int main() {
    // Create three matrices
    Matrix m1, m2, result;

    // Initialize the matrices with random values
    initializeMatrix(m1);
    initializeMatrix(m2);

    // Print the original matrices
    printf("Matrix 1:\n");
    printMatrix(m1);
    printf("\nMatrix 2:\n");
    printMatrix(m2);

    // Add the matrices
    addMatrices(m1, m2, result);

    // Print the result of addition
    printf("\nSum of the matrices:\n");
    printMatrix(result);

    // Subtract the matrices
    subtractMatrices(m1, m2, result);

    // Print the result of subtraction
    printf("\nDifference of the matrices:\n");
    printMatrix(result);

    // Multiply the matrices
    multiplyMatrices(m1, m2, result);

    // Print the result of multiplication
    printf("\nProduct of the matrices:\n");
    printMatrix(result);

    // Calculate the determinant of m1
    double det = determinant(m1);
    printf("\nDeterminant of m1: %.4f\n", det);

    // Calculate the inverse of m1
    if (inverseMatrix(m1, result) == 0) {
        printf("\nInverse of m1:\n");
        printMatrix(result);
    }

    return 0;
}