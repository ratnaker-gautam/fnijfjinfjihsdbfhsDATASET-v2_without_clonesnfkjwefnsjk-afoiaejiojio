//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to initialize a matrix with random values
void initMatrix(int matrix[][3], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = (rand() % 100) - 50;
        }
    }
}

// Function to print a matrix
void printMatrix(int matrix[][3], int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices
void addMatrix(int matrix1[][3], int matrix2[][3], int size, int result[][3]) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// Function to multiply two matrices
void multiplyMatrix(int matrix1[][3], int matrix2[][3], int size, int result[][3]) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            for (int k = 0; k < size; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }
}

int main() {
    int matrix1[][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    int matrix2[][3] = {
        {9, 8, 7},
        {6, 5, 4},
        {3, 2, 1}
    };

    int size = 3;
    int result[size][size];

    // Initialize the matrices
    initMatrix(matrix1, size);
    initMatrix(matrix2, size);

    // Print the matrices
    printf("Matrix 1:\n");
    printMatrix(matrix1, size);
    printf("Matrix 2:\n");
    printMatrix(matrix2, size);

    // Add the matrices
    addMatrix(matrix1, matrix2, size, result);

    // Print the result
    printf("Result:\n");
    printMatrix(result, size);

    // Multiply the matrices
    multiplyMatrix(matrix1, matrix2, size, result);

    // Print the result
    printf("Result:\n");
    printMatrix(result, size);

    return 0;
}