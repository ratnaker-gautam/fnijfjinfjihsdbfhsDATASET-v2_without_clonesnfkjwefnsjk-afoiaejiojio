//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIZE 1000

int main() {
    int i, j, k;
    double a[SIZE], b[SIZE], c[SIZE];
    double alpha = 1.0;

    // Initialize matrices
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            a[i * SIZE + j] = (double)(i + j) / (SIZE * SIZE);
        }
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            b[i * SIZE + j] = (double)i / (SIZE * SIZE);
        }
    }

    // Matrix multiplication
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            c[i * SIZE + j] = 0.0;
            for (k = 0; k < SIZE; k++) {
                c[i * SIZE + j] += a[i * SIZE + k] * b[k * SIZE + j];
            }
        }
    }

    // Iterative refinement with alpha
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            for (k = 0; k < SIZE; k++) {
                c[i * SIZE + j] += alpha * a[i * SIZE + k] * b[k * SIZE + j] - c[i * SIZE + j];
            }
        }
    }

    // Print results
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%lf ", c[i * SIZE + j]);
        }
        printf("\n");
    }

    return 0;
}