//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 10000000

int main(int argc, char *argv[]) {
    int i, j, k;
    double a[SIZE], b[SIZE], c[SIZE];
    double start_time, end_time;

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        a[i] = rand() % 100;
        b[i] = rand() % 100;
    }

    start_time = clock();

    for (i = 0; i < SIZE; i++) {
        c[i] = a[i] + b[i];
    }

    end_time = clock();

    printf("Time taken for addition: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    start_time = clock();

    for (i = 0; i < SIZE; i++) {
        c[i] = a[i] - b[i];
    }

    end_time = clock();

    printf("Time taken for subtraction: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    start_time = clock();

    for (i = 0; i < SIZE; i++) {
        c[i] = a[i] * b[i];
    }

    end_time = clock();

    printf("Time taken for multiplication: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    start_time = clock();

    for (i = 0; i < SIZE; i++) {
        c[i] = a[i] / b[i];
    }

    end_time = clock();

    printf("Time taken for division: %.6f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    return 0;
}