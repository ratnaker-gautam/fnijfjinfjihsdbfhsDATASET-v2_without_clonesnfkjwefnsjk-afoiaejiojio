//Gemma-7B DATASET v1.0 Category: Matrix operations ; Style: calm
#include <stdio.h>
#include <stdlib.h>

void main() {
    int **a = NULL;
    int **b = NULL;
    int **c = NULL;

    a = (int**)malloc(5 * sizeof(int*));
    for (int i = 0; i < 5; i++) {
        a[i] = (int*)malloc(5 * sizeof(int));
    }

    b = (int**)malloc(10 * sizeof(int*));
    for (int i = 0; i < 10; i++) {
        b[i] = (int*)malloc(10 * sizeof(int));
    }

    c = (int**)malloc(20 * sizeof(int*));
    for (int i = 0; i < 20; i++) {
        c[i] = (int*)malloc(20 * sizeof(int));
    }

    // Perform Matrix Operations
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            int sum = 0;
            for (int k = 0; k < 10; k++) {
                sum += a[i][k] * b[k][j];
            }
            c[i][j] = sum;
        }
    }

    // Free Memory
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            free(a[i][j]);
        }
        free(a[i]);
    }

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            free(b[i][j]);
        }
        free(b[i]);
    }

    for (int i = 0; i < 20; i++) {
        for (int j = 0; j < 20; j++) {
            free(c[i][j]);
        }
        free(c[i]);
    }

    free(a);
    free(b);
    free(c);

    return 0;
}