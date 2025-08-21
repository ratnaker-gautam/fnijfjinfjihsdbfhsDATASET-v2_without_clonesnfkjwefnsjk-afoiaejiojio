//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

void fill_array(int *arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void bubble_sort(int *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void quick_sort(int *arr, int left, int right) {
    if (left < right) {
        int pivot = arr[right];
        int i = left - 1;
        
        for (int j = left; j < right; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[right];
        arr[right] = temp;

        int partition_index = i + 1;
        quick_sort(arr, left, partition_index - 1);
        quick_sort(arr, partition_index + 1, right);
    }
}

void benchmark_sorting(void (*sort_function)(int*, int), const char* sort_name) {
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (!array) {
        perror("Failed to allocate memory");
        return;
    }
    
    fill_array(array, ARRAY_SIZE);
    
    clock_t start_time = clock();
    sort_function(array, ARRAY_SIZE);
    clock_t end_time = clock();
    
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    printf("%s took %f seconds to sort %d elements.\n", sort_name, time_taken, ARRAY_SIZE);
    
    free(array);
}

int main() {
    srand(time(NULL));

    printf("Starting benchmark for sorting algorithms...\n\n");

    benchmark_sorting(bubble_sort, "Bubble Sort");
    benchmark_sorting(quick_sort, "Quick Sort");

    printf("\nBenchmarking completed.\n");
    return 0;
}