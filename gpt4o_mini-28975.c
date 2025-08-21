//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

void selection_sort(int arr[], int n) {
    int i, j, min_idx, temp;
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

void bubble_sort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

void generate_random_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 10000; // Random numbers between 0 to 9999
    }
}

void print_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

double benchmark_sort(void (*sort_func)(int[], int), int arr[], int n) {
    clock_t start, end;
    start = clock();
    sort_func(arr, n);
    end = clock();
    return ((double)(end - start)) / CLOCKS_PER_SEC;
}

int main() {
    int arr1[ARRAY_SIZE], arr2[ARRAY_SIZE], arr3[ARRAY_SIZE];

    // Seed random number generator
    srand(time(NULL));

    // Generate a random array
    generate_random_array(arr1, ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr2[i] = arr1[i];
        arr3[i] = arr1[i];
    }

    // Benchmark Selection Sort
    double selection_time = benchmark_sort(selection_sort, arr1, ARRAY_SIZE);
    printf("Selection Sort Time: %f seconds\n", selection_time);

    // Benchmark Bubble Sort
    double bubble_time = benchmark_sort(bubble_sort, arr2, ARRAY_SIZE);
    printf("Bubble Sort Time: %f seconds\n", bubble_time);

    // Benchmark Quicksort
    double quicksort_time = benchmark_sort(quicksort, arr3, ARRAY_SIZE);
    printf("Quicksort Time: %f seconds\n", quicksort_time);

    return 0;
}