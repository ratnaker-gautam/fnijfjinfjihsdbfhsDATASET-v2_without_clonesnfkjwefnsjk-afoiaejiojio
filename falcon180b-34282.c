//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int main() {
    int matrix1[ROWS][COLS] = {{0}};
    int matrix2[ROWS][COLS] = {{0}};
    int sum[ROWS][COLS] = {{0}};
    int i, j, k;

    // Initialize the first matrix
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix1[i][j] = rand() % 100;
        }
    }

    // Initialize the second matrix
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            matrix2[i][j] = rand() % 100;
        }
    }

    // Add the two matrices
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            sum[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }

    // Print the sum matrix
    printf("Sum matrix:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", sum[i][j]);
        }
        printf("\n");
    }

    // Multiply the two matrices
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            for (k = 0; k < ROWS; k++) {
                sum[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }

    // Print the product matrix
    printf("\nProduct matrix:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", sum[i][j]);
        }
        printf("\n");
    }

    return 0;
}