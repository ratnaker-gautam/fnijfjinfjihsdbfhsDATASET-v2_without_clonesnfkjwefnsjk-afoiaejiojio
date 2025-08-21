//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MATRIX_SIZE 4

void generate_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix[i][j] = rand() % 10; // Fill with random numbers 0-9
        }
    }
}

void print_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void transpose_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = i + 1; j < MATRIX_SIZE; j++) {
            // Swap elements to transpose
            int temp = matrix[i][j];
            matrix[i][j] = matrix[j][i];
            matrix[j][i] = temp;
        }
    }
}

int sum_matrix(int matrix[MATRIX_SIZE][MATRIX_SIZE]) {
    int sum = 0;
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            sum += matrix[i][j];
        }
    }
    return sum;
}

void add_scalar(int matrix[MATRIX_SIZE][MATRIX_SIZE], int scalar) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix[i][j] += scalar;
        }
    }
}

void multiply_with_scalar(int matrix[MATRIX_SIZE][MATRIX_SIZE], int scalar) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            matrix[i][j] *= scalar;
        }
    }
}

void subtract_matrices(int a[MATRIX_SIZE][MATRIX_SIZE], int b[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = a[i][j] - b[i][j];
        }
    }
}

void matrix_multiply(int a[MATRIX_SIZE][MATRIX_SIZE], int b[MATRIX_SIZE][MATRIX_SIZE], int result[MATRIX_SIZE][MATRIX_SIZE]) {
    for (int i = 0; i < MATRIX_SIZE; i++) {
        for (int j = 0; j < MATRIX_SIZE; j++) {
            result[i][j] = 0; // Initialize the result matrix cell
            for (int k = 0; k < MATRIX_SIZE; k++) {
                result[i][j] += a[i][k] * b[k][j]; // Perform multiplication
            }
        }
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator 

    // Puzzle setup
    int matrixA[MATRIX_SIZE][MATRIX_SIZE];
    int matrixB[MATRIX_SIZE][MATRIX_SIZE];
    int result[MATRIX_SIZE][MATRIX_SIZE];
    
    // Step 1: Generate two matrices 
    generate_matrix(matrixA);
    generate_matrix(matrixB);
    
    // Step 2: Print the original matrices
    printf("Matrix A:\n");
    print_matrix(matrixA);
    printf("\nMatrix B:\n");
    print_matrix(matrixB);
    
    // Step 3: Transpose matrix A
    transpose_matrix(matrixA);
    printf("\nTransposed Matrix A:\n");
    print_matrix(matrixA);
    
    // Step 4: Add a scalar to both matrices
    int scalar = 3;
    printf("\nAdding scalar %d to Matrix A and Matrix B...\n", scalar);
    add_scalar(matrixA, scalar);
    add_scalar(matrixB, scalar);
    
    // Step 5: Print matrices after addition
    printf("Matrix A after scalar addition:\n");
    print_matrix(matrixA);
    printf("\nMatrix B after scalar addition:\n");
    print_matrix(matrixB);

    // Step 6: Subtract matrices
    subtract_matrices(matrixA, matrixB, result);
    printf("\nResult of Matrix A - Matrix B:\n");
    print_matrix(result);
    
    // Step 7: Multiply matrices
    matrix_multiply(matrixA, matrixB, result);
    printf("\nResult of Matrix A x Matrix B:\n");
    print_matrix(result);

    // Step 8: Calculate and display the total sum of Matrix A
    int totalSumA = sum_matrix(matrixA);
    printf("\nTotal sum of elements in Matrix A: %d\n", totalSumA);

    // Step 9: Multiply Matrix B with a scalar
    printf("\nMultiplying Matrix B by scalar %d...\n", scalar);
    multiply_with_scalar(matrixB, scalar);
    printf("Matrix B after scalar multiplication:\n");
    print_matrix(matrixB);

    // Final Puzzle Statement
    printf("\nYou've completed the puzzling matrix operations! Can you solve similar ones with different scalars or matrices?");

    return 0;
}