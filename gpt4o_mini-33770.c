//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

void populate_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000; // Random numbers between 0 and 999
    }
}

void bubble_sort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j + 1]
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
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
        // Swap arr[min_idx] and arr[i]
        int temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

void copy_array(int *source, int *destination, int size) {
    for (int i = 0; i < size; i++) {
        destination[i] = source[i];
    }
}

void benchmark_sort(void (*sort_function)(int *, int), int *arr, int size, const char *sort_name) {
    int *copy_arr = malloc(size * sizeof(int));
    if (copy_arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    
    copy_array(arr, copy_arr, size);
    
    clock_t start = clock();
    sort_function(copy_arr, size);
    clock_t end = clock();
    
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("%s took %f seconds.\n", sort_name, time_taken);
    
    free(copy_arr);
}

int main() {
    int *arr = malloc(ARRAY_SIZE * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    srand(time(NULL)); // Seed random number generator
    populate_array(arr, ARRAY_SIZE);

    printf("Starting Benchmarking of Sorting Algorithms...\n");
    
    benchmark_sort(bubble_sort, arr, ARRAY_SIZE, "Bubble Sort");
    benchmark_sort(selection_sort, arr, ARRAY_SIZE, "Selection Sort");

    free(arr);
    
    return EXIT_SUCCESS;
}