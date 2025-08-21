//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100000

int main() {
    clock_t start, end;
    double elapsed_secs;

    // Initialize arrays
    int arr[N];
    for (int i = 0; i < N; i++) {
        arr[i] = i % 2 == 0 ? 1 : 0;
    }

    // Warm up
    for (int i = 0; i < N; i++) {
        arr[i] = arr[i] + arr[i];
    }

    // Benchmark 1: Basic addition
    start = clock();
    for (int i = 0; i < N; i++) {
        arr[i] = arr[i] + arr[i];
    }
    end = clock();
    elapsed_secs = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Basic addition: %f seconds\n", elapsed_secs);

    // Benchmark 2: Bitwise AND
    start = clock();
    for (int i = 0; i < N; i++) {
        arr[i] = arr[i] & arr[i];
    }
    end = clock();
    elapsed_secs = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Bitwise AND: %f seconds\n", elapsed_secs);

    // Benchmark 3: String concatenation
    start = clock();
    char str[N];
    for (int i = 0; i < N; i++) {
        str[i] = arr[i] + arr[i];
    }
    end = clock();
    elapsed_secs = (double)(end - start) / CLOCKS_PER_SEC;
    printf("String concatenation: %f seconds\n", elapsed_secs);

    return 0;
}