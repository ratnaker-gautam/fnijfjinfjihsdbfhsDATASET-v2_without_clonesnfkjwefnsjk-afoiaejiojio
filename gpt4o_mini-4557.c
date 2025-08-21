//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

void populate_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;  // Random numbers between 0 and 99
    }
}

void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void insertion_sort(int *array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j = j - 1;
        }
        array[j + 1] = key;
    }
}

void quick_sort(int *array, int left, int right) {
    if (left < right) {
        int pivot = array[right];
        int i = left - 1;
        for (int j = left; j < right; j++) {
            if (array[j] < pivot) {
                i++;
                // Swap
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
        // Swap pivot to the correct position
        int temp = array[i + 1];
        array[i + 1] = array[right];
        array[right] = temp;
        
        int partitionIndex = i + 1;
        quick_sort(array, left, partitionIndex - 1);
        quick_sort(array, partitionIndex + 1, right);
    }
}

void benchmark_sort(void (*sort_func)(int *, int), int *array, int size, const char *sort_name) {
    // Create a copy of the original array for sorting
    int *array_copy = malloc(size * sizeof(int));
    if (!array_copy) {
        perror("Unable to allocate memory for array copy.");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < size; i++) {
        array_copy[i] = array[i];
    }

    clock_t start, end;
    double cpu_time_used;

    start = clock();
    sort_func(array_copy, size);
    end = clock();

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Time taken for %s: %f seconds\n", sort_name, cpu_time_used);
    free(array_copy);
}

int main() {
    srand(time(NULL));  // Seed for random number generation

    // Create an array and populate it with random numbers
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (!array) {
        perror("Unable to allocate memory for array.");
        return EXIT_FAILURE;
    }

    populate_array(array, ARRAY_SIZE);

    // Benchmark each sorting algorithm
    benchmark_sort(bubble_sort, array, ARRAY_SIZE, "Bubble Sort");
    benchmark_sort(insertion_sort, array, ARRAY_SIZE, "Insertion Sort");
    benchmark_sort(quick_sort, array, ARRAY_SIZE, "Quick Sort");

    // Clean up memory
    free(array);
    return 0;
}