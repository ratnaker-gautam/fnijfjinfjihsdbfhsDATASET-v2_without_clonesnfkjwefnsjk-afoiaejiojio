//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: minimalist
/*
 * Matrix Operations Example Program
 *
 * This program performs matrix operations on two matrices.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the dimensions of the matrices
#define N 3
#define M 3

// Define the matrices
int A[N][M] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
int B[N][M] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

// Define the output matrix
int C[N][M];

// Define the function to add two matrices
void add_matrices(int A[N][M], int B[N][M], int C[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

// Define the function to multiply two matrices
void multiply_matrices(int A[N][M], int B[N][M], int C[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            C[i][j] = A[i][j] * B[i][j];
        }
    }
}

// Define the main function
int main() {
    // Add the matrices
    add_matrices(A, B, C);

    // Multiply the matrices
    multiply_matrices(A, B, C);

    // Print the matrices
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    return 0;
}