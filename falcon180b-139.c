//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define SIZE 1000000
#define ITERATIONS 10

int main() {
    int i, j;
    double a[SIZE], b[SIZE], c[SIZE];
    double sum = 0.0;
    clock_t start, end;

    srand(time(NULL));

    // Initialize arrays
    for (i = 0; i < SIZE; i++) {
        a[i] = rand() % 1000;
        b[i] = rand() % 1000;
    }

    // Measure time for addition
    start = clock();
    for (i = 0; i < ITERATIONS; i++) {
        for (j = 0; j < SIZE; j++) {
            c[j] = a[j] + b[j];
        }
    }
    end = clock();
    sum += (double)(end - start) / CLOCKS_PER_SEC;

    // Measure time for multiplication
    start = clock();
    for (i = 0; i < ITERATIONS; i++) {
        for (j = 0; j < SIZE; j++) {
            c[j] = a[j] * b[j];
        }
    }
    end = clock();
    sum += (double)(end - start) / CLOCKS_PER_SEC;

    // Measure time for division
    start = clock();
    for (i = 0; i < ITERATIONS; i++) {
        for (j = 0; j < SIZE; j++) {
            c[j] = a[j] / b[j];
        }
    }
    end = clock();
    sum += (double)(end - start) / CLOCKS_PER_SEC;

    // Measure time for square root
    start = clock();
    for (i = 0; i < ITERATIONS; i++) {
        for (j = 0; j < SIZE; j++) {
            c[j] = sqrt(a[j] + b[j]);
        }
    }
    end = clock();
    sum += (double)(end - start) / CLOCKS_PER_SEC;

    printf("Time taken for addition: %.6f seconds\n", sum / 4.0);
    printf("Time taken for multiplication: %.6f seconds\n", sum / 4.0);
    printf("Time taken for division: %.6f seconds\n", sum / 4.0);
    printf("Time taken for square root: %.6f seconds\n", sum / 4.0);

    return 0;
}