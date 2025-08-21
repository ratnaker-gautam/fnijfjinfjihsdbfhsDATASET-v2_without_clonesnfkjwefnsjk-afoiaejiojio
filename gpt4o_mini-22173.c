//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000

void fill_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 1000; // Fill with random numbers
    }
}

void bubble_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                // Swap the elements
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void selection_sort(int *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < size; j++) {
            if (array[j] < array[min_idx]) {
                min_idx = j;
            }
        }
        // Swap the found minimum element with the first element
        int temp = array[min_idx];
        array[min_idx] = array[i];
        array[i] = temp;
    }
}

void measure_sort_time(void (*sort_func)(int *, int), int *array, int size) {
    int *temp_array = malloc(size * sizeof(int));
    if (temp_array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return;
    }

    // Copy original array to temp_array
    for (int i = 0; i < size; i++) {
        temp_array[i] = array[i];
    }

    clock_t start = clock();
    sort_func(temp_array, size);
    clock_t end = clock();

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Sorting time: %f seconds\n", time_spent);
    free(temp_array);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Allocate memory for the array
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    // Fill the array with random numbers
    fill_array(array, ARRAY_SIZE);
  
    printf("Benchmarking Bubble Sort:\n");
    measure_sort_time(bubble_sort, array, ARRAY_SIZE);

    // Fill the array again with random numbers
    fill_array(array, ARRAY_SIZE);

    printf("Benchmarking Selection Sort:\n");
    measure_sort_time(selection_sort, array, ARRAY_SIZE);
    
    // Free allocated memory
    free(array);
    return 0;
}