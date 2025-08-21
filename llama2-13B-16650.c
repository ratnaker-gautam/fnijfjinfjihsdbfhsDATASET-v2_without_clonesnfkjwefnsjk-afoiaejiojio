//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 100000
#define M 1000
#define K 10

int main() {
    srand(time(NULL));

    // Generate a random matrix
    int mat[N][M] = {0};
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            mat[i][j] = rand() % K;
        }
    }

    // Benchmarking functions
    int sum = 0;
    int prod = 1;

    // Function to compute the sum of the elements in the matrix
    void sum_matrix(int mat[N][M]) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                sum += mat[i][j];
            }
        }
    }

    // Function to compute the product of the elements in the matrix
    void prod_matrix(int mat[N][M]) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                prod *= mat[i][j];
            }
        }
    }

    // Warm-up
    sum_matrix(mat);
    prod_matrix(mat);

    // Measure the time taken for each function
    clock_t start_sum, start_prod;
    double time_sum, time_prod;

    start_sum = clock();
    sum_matrix(mat);
    time_sum = (double)(clock() - start_sum) / CLOCKS_PER_SEC;

    start_prod = clock();
    prod_matrix(mat);
    time_prod = (double)(clock() - start_prod) / CLOCKS_PER_SEC;

    // Print the results
    printf("Sum of the matrix: %d\n", sum);
    printf("Product of the matrix: %d\n", prod);
    printf("Time taken for sum: %f seconds\n", time_sum);
    printf("Time taken for prod: %f seconds\n", time_prod);

    return 0;
}