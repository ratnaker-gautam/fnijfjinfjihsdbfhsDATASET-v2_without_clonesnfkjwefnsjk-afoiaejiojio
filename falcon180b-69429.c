//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 10
#define RANGE 1000

int main() {
    int i, j;
    double a[SIZE][SIZE], b[SIZE][SIZE], c[SIZE][SIZE];
    double alpha, beta;
    double sum;
    clock_t start, end;
    double cpu_time_used;
    srand(time(NULL));

    // Initialize matrices with random values
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            a[i][j] = rand() % RANGE;
            b[i][j] = rand() % RANGE;
            c[i][j] = 0;
        }
    }

    // Print matrices
    printf("Matrix A:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%lf ", a[i][j]);
        }
        printf("\n");
    }

    printf("\nMatrix B:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%lf ", b[i][j]);
        }
        printf("\n");
    }

    // Start timer
    start = clock();

    // Matrix multiplication
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            for (int k = 0; k < SIZE; k++) {
                c[i][j] += a[i][k] * b[k][j];
            }
        }
    }

    // End timer
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    // Print result
    printf("\nResult:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%lf ", c[i][j]);
        }
        printf("\n");
    }

    // Print time taken
    printf("\nTime taken: %lf seconds\n", cpu_time_used);

    return 0;
}