//LLAMA2-13B DATASET v1.0 Category: Matrix operations ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define some constant matrix sizes
#define M 3
#define N 4
#define P 5

// Define some matrices
float A[M][N] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12}
};

float B[N][P] = {
    {13, 14, 15},
    {16, 17, 18},
    {19, 20, 21}
};

float C[M][P] = {0};

// Function to perform matrix multiplication
void mult(float (*A)[N], float (*B)[P]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < P; j++) {
            float sum = 0;
            for (int k = 0; k < N; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }
}

int main() {
    // Perform matrix multiplication
    mult(A, B);

    // Print the result
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < P; j++) {
            printf("%.2f ", C[i][j]);
        }
        printf("\n");
    }

    return 0;
}