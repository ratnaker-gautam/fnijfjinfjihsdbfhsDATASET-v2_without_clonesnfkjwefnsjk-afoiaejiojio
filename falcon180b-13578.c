//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_ITERATIONS 1000

// Function to generate random integers
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to sort an array using quicksort
void quicksort(int arr[], int left, int right) {
    int i = left, j = right;
    int pivot = arr[(left + right) / 2];

    // Partition
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
            j--;
        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    // Recursion
    if (left < j)
        quicksort(arr, left, j);
    if (i < right)
        quicksort(arr, i, right);
}

// Function to benchmark quicksort
void benchmark_quicksort(int arr[], int size) {
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        quicksort(arr, 0, size - 1);
    }
    end = clock();

    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Time taken by quicksort: %lf seconds\n", cpu_time_used);
}

int main() {
    srand(time(NULL));

    int arr[MAX_SIZE];

    // Fill array with random integers
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand_int(1, MAX_SIZE);
    }

    // Benchmark quicksort
    benchmark_quicksort(arr, MAX_SIZE);

    return 0;
}