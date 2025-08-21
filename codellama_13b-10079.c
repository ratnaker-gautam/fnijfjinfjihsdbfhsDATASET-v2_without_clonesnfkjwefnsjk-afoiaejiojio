//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: recursive
// Recursive matrix operations example program

#include <stdio.h>

#define MAX_SIZE 10

// Function to print a matrix
void printMatrix(int matrix[MAX_SIZE][MAX_SIZE]) {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to add two matrices recursively
void addMatrices(int matrix1[MAX_SIZE][MAX_SIZE], int matrix2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE]) {
    if (MAX_SIZE == 1) {
        result[0][0] = matrix1[0][0] + matrix2[0][0];
    } else {
        addMatrices(matrix1, matrix2, result);
        addMatrices(matrix1 + 1, matrix2 + 1, result + 1);
    }
}

// Function to multiply two matrices recursively
void multiplyMatrices(int matrix1[MAX_SIZE][MAX_SIZE], int matrix2[MAX_SIZE][MAX_SIZE], int result[MAX_SIZE][MAX_SIZE]) {
    if (MAX_SIZE == 1) {
        result[0][0] = matrix1[0][0] * matrix2[0][0];
    } else {
        multiplyMatrices(matrix1, matrix2, result);
        multiplyMatrices(matrix1 + 1, matrix2 + 1, result + 1);
    }
}

int main() {
    int matrix1[MAX_SIZE][MAX_SIZE] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };
    int matrix2[MAX_SIZE][MAX_SIZE] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };
    int result[MAX_SIZE][MAX_SIZE];

    // Add two matrices
    addMatrices(matrix1, matrix2, result);
    printMatrix(result);

    // Multiply two matrices
    multiplyMatrices(matrix1, matrix2, result);
    printMatrix(result);

    return 0;
}