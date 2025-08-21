//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 100000       // Size of the matrices
#define BLOCK_SIZE 32  // Optimal block size for cache usage

// Function prototypes
void initialize_matrices(double A[N][N], double B[N][N], double C[N][N]);
void multiply_matrices(double A[N][N], double B[N][N], double C[N][N]);
void print_matrix(double C[N][N]);

// Main: Entry point
int main() {
    double A[N][N], B[N][N], C[N][N];
    clock_t start, end;
    double cpu_time_used;

    initialize_matrices(A, B, C);
    
    start = clock();  // Start timing
    multiply_matrices(A, B, C);
    end = clock();    // End timing

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken for matrix multiplication: %.6f seconds\n", cpu_time_used);
    
    // Optionally print the result
    // print_matrix(C);
    
    return 0;
}

// Function to initialize matrices with random values
void initialize_matrices(double A[N][N], double B[N][N], double C[N][N]) {
    srand(time(NULL));
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = (double)(rand() % 100 + 1);
            B[i][j] = (double)(rand() % 100 + 1);
            C[i][j] = 0.0;  // Initialize C to zero
        }
    }
}

// Optimized matrix multiplication using block matrix approach
void multiply_matrices(double A[N][N], double B[N][N], double C[N][N]) {
    for (int i = 0; i < N; i += BLOCK_SIZE) {
        for (int j = 0; j < N; j += BLOCK_SIZE) {
            for (int k = 0; k < N; k += BLOCK_SIZE) {
                // Block multiplication
                for (int ii = i; ii < i + BLOCK_SIZE && ii < N; ii++) {
                    for (int jj = j; jj < j + BLOCK_SIZE && jj < N; jj++) {
                        double sum = 0.0;
                        for (int kk = k; kk < k + BLOCK_SIZE && kk < N; kk++) {
                            sum += A[ii][kk] * B[kk][jj];
                        }
                        C[ii][jj] += sum;  // Accumulate the sum into the result matrix
                    }
                }
            }
        }
    }
}

// Function to print the resulting matrix (for debugging)
void print_matrix(double C[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%.2f ", C[i][j]);
        }
        printf("\n");
    }
}