//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000
#define LOOP_COUNT 100

void fill_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void bubble_sort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void insertion_sort(int *arr, int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void selection_sort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

void measure_sort_time(void (*sort_func)(int *, int), int *arr, int size) {
    clock_t start, end;
    start = clock();
    sort_func(arr, size);
    end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken: %f seconds\n", time_taken);
}

void run_benchmarks() {
    int *original_array = malloc(ARRAY_SIZE * sizeof(int));
    if (!original_array) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    fill_array(original_array, ARRAY_SIZE);

    int *array_copy = malloc(ARRAY_SIZE * sizeof(int));
    if (!array_copy) {
        free(original_array);
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Benchmarking sorting algorithms on arrays of size %d...\n", ARRAY_SIZE);
    
    for (int i = 0; i < LOOP_COUNT; i++) {
        // Bubble Sort
        printf("Benchmark: Bubble Sort Iteration %d\n", i + 1);
        for (int j = 0; j < ARRAY_SIZE; j++) array_copy[j] = original_array[j];
        measure_sort_time(bubble_sort, array_copy, ARRAY_SIZE);
        
        // Insertion Sort
        printf("Benchmark: Insertion Sort Iteration %d\n", i + 1);
        for (int j = 0; j < ARRAY_SIZE; j++) array_copy[j] = original_array[j];
        measure_sort_time(insertion_sort, array_copy, ARRAY_SIZE);
        
        // Selection Sort
        printf("Benchmark: Selection Sort Iteration %d\n", i + 1);
        for (int j = 0; j < ARRAY_SIZE; j++) array_copy[j] = original_array[j];
        measure_sort_time(selection_sort, array_copy, ARRAY_SIZE);
    }

    free(original_array);
    free(array_copy);
}

int main() {
    srand(time(NULL));
    run_benchmarks();
    return 0;
}