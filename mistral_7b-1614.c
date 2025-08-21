//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX 10000

int main() {
    double pi, sum = 0.0, num;
    clock_t start, end;

    printf("\n***** ENERGETIC ARITHMETIC PROGRAM *****\n");

    // Initializing PI using Leibniz series
    start = clock();
    pi = 0.0;
    for (int i = 1; i <= MAX; i++) {
        num = pow(-1.0, (2 * i - 1) / 2.0) / (2 * i - 1);
        pi += num;
    }
    pi *= 4;
    end = clock();
    printf("PI calculated using Leibniz series: %.16f\n", pi);
    printf("Time taken: %.16fs\n", (end - start) / CLOCKS_PER_SEC);

    // Summing up the first N natural numbers
    sum = 0.0;
    for (int i = 1; i <= MAX; i++) {
        sum += (double) i;
    }
    printf("Sum of first %d natural numbers: %.0f\n", MAX, sum);

    // Multiplying two matrices
    int m = 3, n = 3, p = 3;
    int matrix1[m][n], matrix2[n][p], result[m][p];

    printf("\nEnter elements of first matrix:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &matrix1[i][j]);
        }
    }

    printf("\nEnter elements of second matrix:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < p; j++) {
            scanf("%d", &matrix2[i][j]);
        }
    }

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < p; j++) {
            result[i][j] = 0;
            for (int k = 0; k < n; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }

    printf("\nProduct of entered matrices:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < p; j++) {
            printf("%d ", result[i][j]);
        }
        printf("\n");
    }

    return 0;
}