//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000 // Adjust the size here if you want more or fewer elements

void generate_random_array(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

void print_array(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void bubble_sort(int *array, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        for (size_t j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void selection_sort(int *array, size_t size) {
    for (size_t i = 0; i < size - 1; i++) {
        size_t min_index = i;
        for (size_t j = i + 1; j < size; j++) {
            if (array[j] < array[min_index]) {
                min_index = j;
            }
        }
        int temp = array[i];
        array[i] = array[min_index];
        array[min_index] = temp;
    }
}

void insertion_sort(int *array, size_t size) {
    for (size_t i = 1; i < size; i++) {
        int key = array[i];
        size_t j = i - 1;
        while (j < size && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

double benchmark_sorting_algorithm(void (*sort_function)(int *, size_t), int *array, size_t size) {
    clock_t start_time = clock();
    sort_function(array, size);
    clock_t end_time = clock();
    return (double)(end_time - start_time) / CLOCKS_PER_SEC; // Convert clock ticks to seconds
}

int main() {
    srand(time(NULL)); // Seed the random number generator for random numbers

    // Step 1: Generate an array
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (!array) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    generate_random_array(array, ARRAY_SIZE);
    
    printf("Benchmarking Sorting Algorithms on an array of %d random integers...\n", ARRAY_SIZE);
    
    // Step 2: Benchmark Bubble Sort
    int *array_copy = malloc(ARRAY_SIZE * sizeof(int));
    if (!array_copy) {
        free(array);
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }
    memcpy(array_copy, array, ARRAY_SIZE * sizeof(int));
    double bubble_time = benchmark_sorting_algorithm(bubble_sort, array_copy, ARRAY_SIZE);
    printf("Bubble Sort took %.6f seconds.\n", bubble_time);
    free(array_copy);

    // Step 3: Benchmark Selection Sort
    array_copy = malloc(ARRAY_SIZE * sizeof(int));
    memcpy(array_copy, array, ARRAY_SIZE * sizeof(int));
    double selection_time = benchmark_sorting_algorithm(selection_sort, array_copy, ARRAY_SIZE);
    printf("Selection Sort took %.6f seconds.\n", selection_time);
    free(array_copy);

    // Step 4: Benchmark Insertion Sort
    array_copy = malloc(ARRAY_SIZE * sizeof(int));
    memcpy(array_copy, array, ARRAY_SIZE * sizeof(int));
    double insertion_time = benchmark_sorting_algorithm(insertion_sort, array_copy, ARRAY_SIZE);
    printf("Insertion Sort took %.6f seconds.\n", insertion_time);
    free(array_copy);

    // Clean-up
    free(array);
    printf("Done with the sorting fiesta! 🥳 Now go grab a snack! 🍿\n");

    return EXIT_SUCCESS;
}