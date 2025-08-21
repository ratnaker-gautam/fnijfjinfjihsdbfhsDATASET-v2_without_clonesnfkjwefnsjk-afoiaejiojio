//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 10000

void initialize_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000; // Fill array with random numbers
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

void selection_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[min_index]) {
                min_index = j;
            }
        }
        // Swap
        int temp = array[min_index];
        array[min_index] = array[i];
        array[i] = temp;
    }
}

void insertion_sort(int *array, int size) {
    for (int i = 1; i < size; i++) {
        int key = array[i];
        int j = i - 1;
        while (j >= 0 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

void benchmark_sort(void (*sort_func)(int *, int), int *array, int size, const char *sort_name) {
    clock_t start, end;
    int *temp_array = malloc(size * sizeof(int));
    if (temp_array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    
    memcpy(temp_array, array, size * sizeof(int)); // Copy original array
    
    start = clock();
    sort_func(temp_array, size);
    end = clock();
    
    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    
    printf("%s took %f seconds to execute.\n", sort_name, time_spent);
    
    free(temp_array);
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    int array[MAX_SIZE];
    
    initialize_array(array, MAX_SIZE);
    
    printf("Starting benchmarks for sorting algorithms...\n");
    
    benchmark_sort(bubble_sort, array, MAX_SIZE, "Bubble Sort");
    benchmark_sort(selection_sort, array, MAX_SIZE, "Selection Sort");
    benchmark_sort(insertion_sort, array, MAX_SIZE, "Insertion Sort");
    
    printf("All benchmarks completed.\n");
    
    return 0;
}