//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: scientific
/*
*  Matrix Operations Example Program
*
*  Created by: [Your Name]
*  Date: [Today's Date]
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIZE 3

// Function prototypes
void print_matrix(int matrix[][MATRIX_SIZE]);
void matrix_multiply(int matrix1[][MATRIX_SIZE], int matrix2[][MATRIX_SIZE], int result[][MATRIX_SIZE]);
void matrix_add(int matrix1[][MATRIX_SIZE], int matrix2[][MATRIX_SIZE], int result[][MATRIX_SIZE]);
void matrix_subtract(int matrix1[][MATRIX_SIZE], int matrix2[][MATRIX_SIZE], int result[][MATRIX_SIZE]);

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Declare matrices
    int matrix1[MATRIX_SIZE][MATRIX_SIZE];
    int matrix2[MATRIX_SIZE][MATRIX_SIZE];
    int result[MATRIX_SIZE][MATRIX_SIZE];

    // Populate matrices with random values
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix1[i][j] = rand() % 10;
            matrix2[i][j] = rand() % 10;
        }
    }

    // Print matrices
    printf("Matrix 1:\n");
    print_matrix(matrix1);
    printf("\nMatrix 2:\n");
    print_matrix(matrix2);

    // Multiply matrices
    printf("\nMultiplying matrices...\n");
    matrix_multiply(matrix1, matrix2, result);

    // Print result
    printf("\nResult:\n");
    print_matrix(result);

    // Add matrices
    printf("\nAdding matrices...\n");
    matrix_add(matrix1, matrix2, result);

    // Print result
    printf("\nResult:\n");
    print_matrix(result);

    // Subtract matrices
    printf("\nSubtracting matrices...\n");
    matrix_subtract(matrix1, matrix2, result);

    // Print result
    printf("\nResult:\n");
    print_matrix(result);

    return 0;
}

void print_matrix(int matrix[][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void matrix_multiply(int matrix1[][MATRIX_SIZE], int matrix2[][MATRIX_SIZE], int result[][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            int sum = 0;
            for (int k = 0; k < MATRIX_SIZE; k++) {
                sum += matrix1[i][k] * matrix2[k][j];
            }
            result[i][j] = sum;
        }
    }
}

void matrix_add(int matrix1[][MATRIX_SIZE], int matrix2[][MATRIX_SIZE], int result[][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void matrix_subtract(int matrix1[][MATRIX_SIZE], int matrix2[][MATRIX_SIZE], int result[][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = matrix1[i][j] - matrix2[i][j];
        }
    }
}