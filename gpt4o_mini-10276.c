//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

void initialize_array(int *arr, size_t size) {
    for (size_t i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void bubble_sort(int *arr, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        for (size_t j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void selection_sort(int *arr, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        size_t min_idx = i;
        for (size_t j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr[i];
        arr[i] = arr[min_idx];
        arr[min_idx] = temp;
    }
}

void insertion_sort(int *arr, size_t size) {
    for (size_t i = 1; i < size; i++) {
        int key = arr[i];
        size_t j = i - 1;
        while (j < size && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void benchmark_sort(void (*sort_function)(int *, size_t), int *arr, size_t size, const char *sort_name) {
    clock_t start, end;

    // Copy the original array to preserve unsorted state
    int *temp_arr = (int *)malloc(size * sizeof(int));
    if (!temp_arr) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < size; i++) {
        temp_arr[i] = arr[i];
    }

    start = clock();
    sort_function(temp_arr, size);
    end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%s took %f seconds to sort an array of size %zu.\n", sort_name, time_taken, size);

    free(temp_arr);
}

int main() {
    srand(time(NULL));

    int *arr = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (!arr) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    initialize_array(arr, ARRAY_SIZE);

    printf("Benchmarking various sorting algorithms...\n");

    benchmark_sort(bubble_sort, arr, ARRAY_SIZE, "Bubble Sort");
    benchmark_sort(selection_sort, arr, ARRAY_SIZE, "Selection Sort");
    benchmark_sort(insertion_sort, arr, ARRAY_SIZE, "Insertion Sort");

    free(arr);
    return EXIT_SUCCESS;
}