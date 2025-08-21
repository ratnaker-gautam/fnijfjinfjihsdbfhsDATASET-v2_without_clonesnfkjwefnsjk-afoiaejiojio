//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include <float.h>

#define ARRAY_SIZE 100000
#define ITERATIONS 1000

void populate_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100; // Populate with random integers from 0 to 99
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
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
            j--;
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
        swap(&arr[min_idx], &arr[i]);
    }
}

void benchmark_sort(void (*sort_function)(int *, int), const char *name) {
    int *arr = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (!arr) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    populate_array(arr, ARRAY_SIZE);
    
    clock_t start = clock();
    for (int i = 0; i < ITERATIONS; i++) {
        populate_array(arr, ARRAY_SIZE);
        sort_function(arr, ARRAY_SIZE);
    }
    clock_t end = clock();
    
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%s took %f seconds to sort %d arrays of size %d\n", name, time_spent, ITERATIONS, ARRAY_SIZE);
    
    free(arr);
}

int main() {
    srand(time(NULL));
    
    printf("Benchmarking sorting algorithms...\n");
    
    benchmark_sort(bubble_sort, "Bubble Sort");
    benchmark_sort(insertion_sort, "Insertion Sort");
    benchmark_sort(selection_sort, "Selection Sort");
    
    return 0;
}