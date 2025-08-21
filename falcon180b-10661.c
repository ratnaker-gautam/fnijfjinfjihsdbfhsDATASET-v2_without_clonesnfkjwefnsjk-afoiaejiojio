//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000000

void generate_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % size;
    }
}

int binary_search(int* arr, int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}

void benchmark_binary_search(int* arr, int size, int num_iterations) {
    int target = rand() % size;

    clock_t start_time = clock();

    for (int i = 0; i < num_iterations; i++) {
        int result = binary_search(arr, size, target);
    }

    clock_t end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    printf("Time taken for %d iterations: %.6f seconds\n", num_iterations, elapsed_time);
}

int main() {
    int arr[SIZE];
    generate_array(arr, SIZE);

    int num_iterations = 1000000;

    printf("Benchmarking binary search with %d iterations...\n", num_iterations);
    benchmark_binary_search(arr, SIZE, num_iterations);

    return 0;
}