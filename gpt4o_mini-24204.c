//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 512 // Define the size of the matrix
#define BLOCK_SIZE 16 // Define the size of the block for tiling

// Function to multiply two matrices
void matrix_multiply(float A[N][N], float B[N][N], float C[N][N]) {
    for (int i = 0; i < N; i += BLOCK_SIZE) {
        for (int j = 0; j < N; j += BLOCK_SIZE) {
            for (int k = 0; k < N; k += BLOCK_SIZE) {
                // Perform block multiplication
                for (int bi = i; bi < i + BLOCK_SIZE && bi < N; ++bi) {
                    for (int bj = j; bj < j + BLOCK_SIZE && bj < N; ++bj) {
                        float sum = 0.0;
                        for (int bk = k; bk < k + BLOCK_SIZE && bk < N; ++bk) {
                            sum += A[bi][bk] * B[bk][bj];
                        }
                        C[bi][bj] += sum;
                    }
                }
            }
        }
    }
}

// Function to initialize a matrix with random values
void initialize_matrix(float matrix[N][N]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            matrix[i][j] = (float)(rand() % 100);
        }
    }
}

// Function to print matrix (for debugging purposes)
void print_matrix(float matrix[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%.2f ", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    float A[N][N], B[N][N], C[N][N];

    // Initialize matrices
    initialize_matrix(A);
    initialize_matrix(B);

    // Initialize the result matrix to zero
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            C[i][j] = 0.0;
        }
    }

    clock_t start = clock(); // Start timing

    // Multiply matrices
    matrix_multiply(A, B, C);
    
    clock_t end = clock(); // End timing

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Matrix multiplication completed in %.6f seconds.\n", time_spent);

    // Optionally, print the result matrix
    // print_matrix(C);

    return 0;
}