//MISTRAL-7B DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define M 1000
#define K 1000

// Function to perform matrix multiplication using arrays
void multiply(int a[N][K], int b[K][M], int c[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            c[i][j] = 0;
            for (int k = 0; k < K; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// Function to initialize random values for matrices
void init_matrices(int a[N][K], int b[K][M], int c[N][M]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < K; j++) {
            a[i][j] = rand() % 10;
        }
    }

    for (int i = 0; i < K; i++) {
        for (int j = 0; j < M; j++) {
            b[i][j] = rand() % 10;
        }
    }
}

int main() {
    int a[N][K], b[K][M], c[N][M];

    srand(time(NULL));

    // Initialize matrices with random values
    init_matrices(a, b, c);

    // Measure time before multiplying matrices
    clock_t start = clock();

    // Perform matrix multiplication
    multiply(a, b, c);

    // Measure time after multiplying matrices
    clock_t end = clock();

    // Calculate and print elapsed time in microseconds
    double elapsed_time = (double)(end - start) / CLOCKS_PER_SEC * 1000000;
    printf("Elapsed time: %.10fs\n", elapsed_time / 1000000);

    return 0;
}