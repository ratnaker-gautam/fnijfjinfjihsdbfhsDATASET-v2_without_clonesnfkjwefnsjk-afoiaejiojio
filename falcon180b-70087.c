//Falcon-180B DATASET v1.0 Category: Educational ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    int matrix[SIZE][SIZE];
    int i, j;

    // Initialize matrix with random values
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            matrix[i][j] = rand() % 100;
        }
    }

    // Print matrix
    printf("Matrix:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Calculate sum of each row and column
    int row_sum[SIZE], col_sum[SIZE];
    for (i = 0; i < SIZE; i++) {
        row_sum[i] = 0;
        for (j = 0; j < SIZE; j++) {
            row_sum[i] += matrix[i][j];
        }
    }
    for (j = 0; j < SIZE; j++) {
        col_sum[j] = 0;
        for (i = 0; i < SIZE; i++) {
            col_sum[j] += matrix[i][j];
        }
    }

    // Print row and column sums
    printf("\nRow sums:\n");
    for (i = 0; i < SIZE; i++) {
        printf("Row %d sum: %d\n", i+1, row_sum[i]);
    }

    printf("\nColumn sums:\n");
    for (j = 0; j < SIZE; j++) {
        printf("Column %d sum: %d\n", j+1, col_sum[j]);
    }

    return 0;
}