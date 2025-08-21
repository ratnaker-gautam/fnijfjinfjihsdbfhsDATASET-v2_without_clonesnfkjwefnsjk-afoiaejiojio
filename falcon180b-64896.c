//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int main() {
    int matrix[ROWS][COLS];
    int i, j;
    srand(time(NULL));

    // Initialize matrix with random values
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix[i][j] = rand() % 100;
        }
    }

    // Print the matrix
    printf("The original matrix is:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // Transpose the matrix
    int transpose[COLS][ROWS];
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            transpose[j][i] = matrix[i][j];
        }
    }

    // Print the transposed matrix
    printf("\nThe transposed matrix is:\n");
    for (i = 0; i < COLS; i++) {
        for (j = 0; j < ROWS; j++) {
            printf("%d ", transpose[i][j]);
        }
        printf("\n");
    }

    // Calculate the sum of each row and column
    int row_sum[ROWS];
    int col_sum[COLS];
    for (i = 0; i < ROWS; i++) {
        row_sum[i] = 0;
        for (j = 0; j < COLS; j++) {
            row_sum[i] += matrix[i][j];
        }
    }
    for (i = 0; i < COLS; i++) {
        col_sum[i] = 0;
        for (j = 0; j < ROWS; j++) {
            col_sum[i] += matrix[j][i];
        }
    }

    // Print the row and column sums
    printf("\nThe row sums are:\n");
    for (i = 0; i < ROWS; i++) {
        printf("%d ", row_sum[i]);
    }
    printf("\n");

    printf("\nThe column sums are:\n");
    for (i = 0; i < COLS; i++) {
        printf("%d ", col_sum[i]);
    }
    printf("\n");

    return 0;
}