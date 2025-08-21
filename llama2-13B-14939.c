//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STR_LEN 1024
#define BENCHMARK_ITERATIONS 10000
#define WARMUP_ITERATIONS 500

void init_array(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        arr[i] = i + 1;
    }
}

void print_stats(int *arr, int size, int iterations) {
    int i, j, sum = 0;
    for (i = 0; i < size; i++) {
        sum += arr[i];
    }
    for (j = 0; j < size; j++) {
        printf("%d ", arr[j]);
    }
    printf("\n");
    printf("Sum: %d\n", sum);
}

int main() {
    int arr[1024];
    int i, j;
    clock_t start, end;

    init_array(arr, 1024);

    for (i = 0; i < WARMUP_ITERATIONS; i++) {
        for (j = 0; j < 1024; j++) {
            arr[j] = j + 1;
        }
    }

    start = clock();
    for (i = 0; i < BENCHMARK_ITERATIONS; i++) {
        for (j = 0; j < 1024; j++) {
            arr[j] = j + 1;
        }
    }
    end = clock();

    print_stats(arr, 1024, BENCHMARK_ITERATIONS);

    printf("Time taken: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}