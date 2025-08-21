//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 1024
#define BENCHMARK_ITERATIONS 10000

void bench_sort(int arr[], int n) {
    int i, j, temp;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (arr[i] > arr[j]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void bench_search(int arr[], int n, int target) {
    int i;

    for (i = 0; i < n; i++) {
        if (arr[i] == target) {
            printf("Found %d at index %d\n", target, i);
            return;
        }
    }

    printf("Not found\n");
}

int main() {
    int arr[MAX_LENGTH];
    int i, j, n;
    clock_t start, end;

    // Initialize the array with random numbers
    for (i = 0; i < MAX_LENGTH; i++) {
        arr[i] = rand() % 100;
    }

    // Benchmark sorting
    for (n = 1; n <= BENCHMARK_ITERATIONS; n++) {
        start = clock();
        bench_sort(arr, MAX_LENGTH);
        end = clock();
        printf("Sorting took %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    }

    // Benchmark searching
    for (n = 1; n <= BENCHMARK_ITERATIONS; n++) {
        start = clock();
        bench_search(arr, MAX_LENGTH, 42);
        end = clock();
        printf("Searching took %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);
    }

    return 0;
}