//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <inttypes.h>

#define N 100000
#define M 100
#define K 5

struct my_struct {
    int a;
    int b;
    int c;
};

void my_function(struct my_struct *arr) {
    for (int i = 0; i < N; i++) {
        arr[i].a = i % M;
        arr[i].b = i % K;
        arr[i].c = i % N;
    }
}

int main() {
    struct my_struct arr[N];
    clock_t start, end;

    // Initialize array with random values
    for (int i = 0; i < N; i++) {
        arr[i].a = rand() % M;
        arr[i].b = rand() % K;
        arr[i].c = rand() % N;
    }

    // Warm-up run
    my_function(arr);

    // Measure execution time
    start = clock();
    for (int i = 0; i < M; i++) {
        my_function(arr);
    }
    end = clock();

    // Calculate execution time per iteration
    double exec_time = (end - start) / M;

    // Print results
    printf("Benchmarking my_function() with N = %d, M = %d, K = %d\n", N, M, K);
    printf("Execution time per iteration: %f seconds\n", exec_time);

    return 0;
}