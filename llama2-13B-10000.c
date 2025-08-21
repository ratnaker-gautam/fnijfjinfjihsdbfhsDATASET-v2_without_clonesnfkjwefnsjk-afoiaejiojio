//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 1000
#define M 100

int main() {
    int i, j, k;
    double start, end, elapsed;
    double sum = 0;
    char str[N];

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        str[i] = (rand() % 26) + 'a';
    }

    for (j = 0; j < M; j++) {
        for (k = 0; k < N; k++) {
            sum += str[k] - 'a';
        }
    }

    start = clock();
    for (j = 0; j < M; j++) {
        for (k = 0; k < N; k++) {
            sum += str[k] - 'a';
        }
    }

    end = clock();
    elapsed = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Benchmarking Example Program\n");
    printf("------------------------------\n");
    printf(" Randome String Generator\n");
    printf("-------------------------\n");
    printf("Generating %d random strings of length %d\n", N, M);
    printf("Computing the sum of all characters in each string\n");
    printf("----------------------------------------------\n");
    printf("Time taken: %f seconds\n", elapsed);
    printf("Average time per string: %f seconds\n", elapsed / N);
    printf("Total time: %f seconds\n", elapsed * N);
    printf("Memory used: %d bytes\n", sizeof(str));

    return 0;
}