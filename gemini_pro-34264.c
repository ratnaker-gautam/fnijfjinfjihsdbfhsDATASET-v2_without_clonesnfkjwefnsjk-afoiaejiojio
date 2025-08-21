//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define ARRAY_SIZE 1000000
#define ITERATIONS 1000

// Function prototypes
double benchmark_bubble_sort(int *arr, int size);
double benchmark_selection_sort(int *arr, int size);
double benchmark_insertion_sort(int *arr, int size);
double benchmark_quick_sort(int *arr, int size);
double benchmark_merge_sort(int *arr, int size);

// Main function
int main() {
    // Create an array of random numbers
    int *arr = malloc(ARRAY_SIZE * sizeof(int));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % ARRAY_SIZE;
    }

    // Benchmark each sorting algorithm
    double bubble_sort_time = benchmark_bubble_sort(arr, ARRAY_SIZE);
    double selection_sort_time = benchmark_selection_sort(arr, ARRAY_SIZE);
    double insertion_sort_time = benchmark_insertion_sort(arr, ARRAY_SIZE);
    double quick_sort_time = benchmark_quick_sort(arr, ARRAY_SIZE);
    double merge_sort_time = benchmark_merge_sort(arr, ARRAY_SIZE);

    // Print the results
    printf("Bubble sort: %.6f seconds\n", bubble_sort_time);
    printf("Selection sort: %.6f seconds\n", selection_sort_time);
    printf("Insertion sort: %.6f seconds\n", insertion_sort_time);
    printf("Quick sort: %.6f seconds\n", quick_sort_time);
    printf("Merge sort: %.6f seconds\n", merge_sort_time);

    // Free the allocated memory
    free(arr);

    return 0;
}

// Function to benchmark bubble sort
double benchmark_bubble_sort(int *arr, int size) {
    clock_t start = clock();

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    clock_t end = clock();

    return (double)(end - start) / CLOCKS_PER_SEC;
}

// Function to benchmark selection sort
double benchmark_selection_sort(int *arr, int size) {
    clock_t start = clock();

    for (int i = 0; i < size - 1; i++) {
        int min_idx = i;

        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }

        int temp = arr[i];
        arr[i] = arr[min_idx];
        arr[min_idx] = temp;
    }

    clock_t end = clock();

    return (double)(end - start) / CLOCKS_PER_SEC;
}

// Function to benchmark insertion sort
double benchmark_insertion_sort(int *arr, int size) {
    clock_t start = clock();

    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && key < arr[j]) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }

    clock_t end = clock();

    return (double)(end - start) / CLOCKS_PER_SEC;
}

// Function to benchmark quick sort
double benchmark_quick_sort(int *arr, int size) {
    clock_t start = clock();

    quick_sort_helper(arr, 0, size - 1);

    clock_t end = clock();

    return (double)(end - start) / CLOCKS_PER_SEC;
}

void quick_sort_helper(int *arr, int low, int high) {
    if (low < high) {
        int pivot = arr[(low + high) / 2];
        int i = low - 1;
        int j = high + 1;

        while (1) {
            while (arr[++i] < pivot);
            while (arr[--j] > pivot);

            if (i >= j) {
                break;
            }

            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }

        quick_sort_helper(arr, low, i - 1);
        quick_sort_helper(arr, i + 1, high);
    }
}

// Function to benchmark merge sort
double benchmark_merge_sort(int *arr, int size) {
    clock_t start = clock();

    merge_sort_helper(arr, 0, size - 1);

    clock_t end = clock();

    return (double)(end - start) / CLOCKS_PER_SEC;
}

void merge_sort_helper(int *arr, int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;

        merge_sort_helper(arr, low, mid);
        merge_sort_helper(arr, mid + 1, high);

        merge(arr, low, mid, high);
    }
}

void merge(int *arr, int low, int mid, int high) {
    int *temp = malloc((high - low + 1) * sizeof(int));

    int i = low;
    int j = mid + 1;
    int k = 0;

    while (i <= mid && j <= high) {
        if (arr[i] < arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    while (j <= high) {
        temp[k++] = arr[j++];
    }

    for (i = low; i <= high; i++) {
        arr[i] = temp[i - low];
    }

    free(temp);
}