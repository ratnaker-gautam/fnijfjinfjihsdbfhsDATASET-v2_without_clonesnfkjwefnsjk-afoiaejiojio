//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000
#define TRIALS 10

void initialize_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000;
    }
}

void bubble_sort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void quick_sort(int *arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = (low - 1);

        for (int j = low; j < high; j++) {
            if (arr[j] <= pivot) {
                i++;
                // Swap
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        // Swap pivot
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;

        int pi = i + 1;
        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

void benchmark_sorting() {
    int array[ARRAY_SIZE];
    double bubble_time, quick_time;
    clock_t start, end;

    printf("\n--- Sorting Algorithm Benchmarking ---\n");
    
    for (int trial = 0; trial < TRIALS; trial++) {
        initialize_array(array, ARRAY_SIZE);

        // Bubble Sort Benchmark
        int *bubble_array = malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            bubble_array[i] = array[i];
        }

        start = clock();
        bubble_sort(bubble_array, ARRAY_SIZE);
        end = clock();
        bubble_time = (double)(end - start) / CLOCKS_PER_SEC;

        // Quick Sort Benchmark
        int *quick_array = malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            quick_array[i] = array[i];
        }

        start = clock();
        quick_sort(quick_array, 0, ARRAY_SIZE - 1);
        end = clock();
        quick_time = (double)(end - start) / CLOCKS_PER_SEC;

        printf("Trial %d: Bubble Sort took %.5f seconds, Quick Sort took %.5f seconds\n",
            trial + 1, bubble_time, quick_time);

        free(bubble_array);
        free(quick_array);
    }

    printf("\n--- Benchmarking Complete ---\n");
}

int main() {
    srand(time(NULL));
    benchmark_sorting();
    return 0;
}