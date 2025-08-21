//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <omp.h>

#define SIZE 1024 // Define the size of the matrix
#define MAX_VAL 100 // Define the maximum value for random numbers

void initialize_matrix(int matrix[SIZE][SIZE]) {
    // Using OpenMP to parallelize the matrix initialization
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % MAX_VAL; // Assign random values to the matrix
        }
    }
}

void print_matrix(int matrix[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%3d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void multiply_matrices(int A[SIZE][SIZE], int B[SIZE][SIZE], int C[SIZE][SIZE]) {
    // Using OpenMP to parallelize the matrix multiplication
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            C[i][j] = 0; // Initialize the result cell
            for (int k = 0; k < SIZE; k++) {
                C[i][j] += A[i][k] * B[k][j]; // Multiply and accumulate
            }
        }
    }
}

int main() {
    // Seed for random number generation
    srand(42);

    // Allocate memory for matrices
    int A[SIZE][SIZE], B[SIZE][SIZE], C[SIZE][SIZE];

    // Initialize matrices A and B
    initialize_matrix(A);
    initialize_matrix(B);

    // Print matrices A and B
    printf("Matrix A:\n");
    print_matrix(A);
    
    printf("Matrix B:\n");
    print_matrix(B);

    // Perform matrix multiplication C = A * B
    multiply_matrices(A, B, C);

    // Print the resulting matrix C
    printf("Resultant Matrix C (A * B):\n");
    print_matrix(C);

    return 0;
}