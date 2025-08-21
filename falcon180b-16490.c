//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int main() {
    int matrix[ROWS][COLS];
    int i, j;

    // Initialize matrix with random values
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 100;
        }
    }

    // Print matrix
    printf("Original matrix:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Transpose matrix
    int transpose[COLS][ROWS];
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            transpose[j][i] = matrix[i][j];
        }
    }

    // Print transposed matrix
    printf("\nTransposed matrix:\n");
    for (i = 0; i < COLS; i++) {
        for (j = 0; j < ROWS; j++) {
            printf("%d ", transpose[i][j]);
        }
        printf("\n");
    }

    // Calculate sum of elements in matrix
    int sum = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            sum += matrix[i][j];
        }
    }
    printf("\nSum of elements in matrix: %d\n", sum);

    // Calculate average of elements in matrix
    double avg = (double) sum / (ROWS * COLS);
    printf("Average of elements in matrix: %.2f\n", avg);

    // Calculate product of elements in matrix
    int product = 1;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            product *= matrix[i][j];
        }
    }
    printf("Product of elements in matrix: %d\n", product);

    return 0;
}