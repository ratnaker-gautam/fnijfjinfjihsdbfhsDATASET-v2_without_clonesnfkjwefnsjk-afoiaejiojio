//Falcon-180B DATASET v1.0 Category: Matrix operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 10

int main() {
    int i, j, k;
    double a[SIZE][SIZE], b[SIZE][SIZE], c[SIZE][SIZE];
    double sum = 0;

    srand(time(0));

    // Populate matrices with random numbers
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            a[i][j] = rand() % 100;
            b[i][j] = rand() % 100;
        }
    }

    // Print matrices
    printf("Matrix A:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }

    printf("Matrix B:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", b[i][j]);
        }
        printf("\n");
    }

    // Add matrices
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            c[i][j] = a[i][j] + b[i][j];
        }
    }

    // Print sum of matrices
    printf("Sum of matrices:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    // Multiply matrices
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            for (k = 0; k < SIZE; k++) {
                sum += a[i][k] * b[k][j];
            }
            c[i][j] = sum;
            sum = 0;
        }
    }

    // Print product of matrices
    printf("Product of matrices:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", c[i][j]);
        }
        printf("\n");
    }

    return 0;
}