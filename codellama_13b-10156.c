//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: paranoid
/*
 *  Example program for unique C Matrix operations in a paranoid style
 *  Author: [Your Name]
 *  Date:   [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MATRIX_SIZE 100

// Function to generate a random matrix
void generate_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix[i][j] = rand() % 10;
        }
    }
}

// Function to print a matrix
void print_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Function to perform element-wise addition of two matrices
void add_matrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

// Function to perform element-wise multiplication of two matrices
void multiply_matrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = matrix1[i][j] * matrix2[i][j];
        }
    }
}

// Function to perform element-wise division of two matrices
void divide_matrices(int matrix1[MATRIX_SIZE][MATRIX_SIZE], int matrix2[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = matrix1[i][j] / matrix2[i][j];
        }
    }
}

int main() {
    int matrix1[MATRIX_SIZE][MATRIX_SIZE], matrix2[MATRIX_SIZE][MATRIX_SIZE], result[MATRIX_SIZE][MATRIX_SIZE];

    // Generate two random matrices
    generate_matrix(matrix1);
    generate_matrix(matrix2);

    // Print the matrices
    printf("Matrix 1:\n");
    print_matrix(matrix1);
    printf("Matrix 2:\n");
    print_matrix(matrix2);

    // Perform element-wise addition of the matrices
    add_matrices(matrix1, matrix2, result);
    printf("Addition:\n");
    print_matrix(result);

    // Perform element-wise multiplication of the matrices
    multiply_matrices(matrix1, matrix2, result);
    printf("Multiplication:\n");
    print_matrix(result);

    // Perform element-wise division of the matrices
    divide_matrices(matrix1, matrix2, result);
    printf("Division:\n");
    print_matrix(result);

    return 0;
}