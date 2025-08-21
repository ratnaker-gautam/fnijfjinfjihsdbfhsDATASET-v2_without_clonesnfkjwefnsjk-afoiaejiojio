//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000

void bubble_sort(int arr[], int n);
void selection_sort(int arr[], int n);
void insertion_sort(int arr[], int n);
void generate_random_array(int arr[], int n);
double measure_sort_time(void (*sort_func)(int[], int), int arr[], int n);

int main() {
    int array[ARRAY_SIZE];
    
    // Seed the random number generator
    srand(time(NULL));

    // Benchmark Bubble Sort
    generate_random_array(array, ARRAY_SIZE);
    double bubble_sort_time = measure_sort_time(bubble_sort, array, ARRAY_SIZE);
    printf("Bubble Sort Time: %f seconds\n", bubble_sort_time);

    // Benchmark Selection Sort
    generate_random_array(array, ARRAY_SIZE);
    double selection_sort_time = measure_sort_time(selection_sort, array, ARRAY_SIZE);
    printf("Selection Sort Time: %f seconds\n", selection_sort_time);

    // Benchmark Insertion Sort
    generate_random_array(array, ARRAY_SIZE);
    double insertion_sort_time = measure_sort_time(insertion_sort, array, ARRAY_SIZE);
    printf("Insertion Sort Time: %f seconds\n", insertion_sort_time);

    return 0;
}

void bubble_sort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap arr[j] and arr[j+1]
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void selection_sort(int arr[], int n) {
    int i, j, min_idx, temp;
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        // Swap arr[min_idx] and arr[i]
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
}

void insertion_sort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void generate_random_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000; // Random integers between 0 and 9999
    }
}

double measure_sort_time(void (*sort_func)(int[], int), int arr[], int n) {
    clock_t start_time, end_time;
    int *arr_copy = malloc(n * sizeof(int));
    
    if (arr_copy == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n; i++) {
        arr_copy[i] = arr[i];
    }

    start_time = clock();
    sort_func(arr_copy, n);
    end_time = clock();

    free(arr_copy);
    return ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
}