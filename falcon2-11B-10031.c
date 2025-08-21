//Falcon2-11B DATASET v1.0 Category: Matrix operations ; Style: random
#include <stdio.h>
#include <stdlib.h>

// Define a function to print a matrix
void printMatrix(int matrix[][2], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Define a function to add two matrices
void addMatrices(int matrix1[][2], int matrix2[][2], int rows, int cols, int result[][2]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// Define a function to multiply two matrices
void multiplyMatrices(int matrix1[][2], int matrix2[][2], int rows1, int cols1, int rows2, int cols2, int result[][2]) {
    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols2; j++) {
            int sum = 0;
            for (int k = 0; k < cols1; k++) {
                sum += matrix1[i][k] * matrix2[k][j];
            }
            result[i][j] = sum;
        }
    }
}

// Define a main function
int main() {
    // Create a 2x2 matrix
    int matrix1[2][2] = {{1, 2}, {3, 4}};
    // Create a 2x2 matrix
    int matrix2[2][2] = {{5, 6}, {7, 8}};
    // Create a 2x2 matrix
    int result[2][2];

    // Add the two matrices
    addMatrices(matrix1, matrix2, 2, 2, result);
    // Print the result matrix
    printMatrix(result, 2, 2);

    // Create a 2x2 matrix
    int matrix3[2][2] = {{9, 10}, {11, 12}};
    // Create a 2x2 matrix
    int matrix4[2][2] = {{13, 14}, {15, 16}};
    // Create a 2x2 matrix
    int result2[2][2];

    // Multiply the two matrices
    multiplyMatrices(matrix3, matrix4, 2, 2, 2, 2, result2);
    // Print the result matrix
    printMatrix(result2, 2, 2);

    return 0;
}