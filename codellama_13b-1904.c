//Code Llama-13B DATASET v1.0 Category: Matrix operations ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10

int main() {
    int i, j;
    int matrix[N][N];

    // Initialize the matrix with random values
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            matrix[i][j] = rand() % 100;
        }
    }

    // Print the matrix
    printf("The matrix is:\n");
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Perform matrix operations
    int sum = 0;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            sum += matrix[i][j];
        }
    }
    printf("The sum of all elements in the matrix is: %d\n", sum);

    int product = 1;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            product *= matrix[i][j];
        }
    }
    printf("The product of all elements in the matrix is: %d\n", product);

    // Print the transposed matrix
    printf("The transposed matrix is:\n");
    for (j = 0; j < N; j++) {
        for (i = 0; i < N; i++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}