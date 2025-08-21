//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

void initialize_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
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

void selection_sort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        int temp = arr[i];
        arr[i] = arr[min_index];
        arr[min_index] = temp;
    }
}

void insertion_sort(int *arr, int size) {
    for (int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void copy_array(int *source, int *destination, int size) {
    for (int i = 0; i < size; i++) {
        destination[i] = source[i];
    }
}

void benchmark_sort(void (*sort_function)(int *, int), int *arr, int size) {
    clock_t start_time, end_time;
    start_time = clock();
    
    sort_function(arr, size);
    
    end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Time taken by %s: %f seconds\n", __func__, time_taken);
}

int main() {
    srand(time(NULL));

    int *arr = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    initialize_array(arr, ARRAY_SIZE);
    
    // Benchmark Bubble Sort
    int *bubble_arr = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (bubble_arr == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        free(arr);
        return EXIT_FAILURE;
    }
    copy_array(arr, bubble_arr, ARRAY_SIZE);
    benchmark_sort(bubble_sort, bubble_arr, ARRAY_SIZE);
    free(bubble_arr);

    // Benchmark Selection Sort
    int *selection_arr = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (selection_arr == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        free(arr);
        return EXIT_FAILURE;
    }
    copy_array(arr, selection_arr, ARRAY_SIZE);
    benchmark_sort(selection_sort, selection_arr, ARRAY_SIZE);
    free(selection_arr);

    // Benchmark Insertion Sort
    int *insertion_arr = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (insertion_arr == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        free(arr);
        return EXIT_FAILURE;
    }
    copy_array(arr, insertion_arr, ARRAY_SIZE);
    benchmark_sort(insertion_sort, insertion_arr, ARRAY_SIZE);
    free(insertion_arr);

    // Free the original array
    free(arr);

    return EXIT_SUCCESS;
}