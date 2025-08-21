//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define ARRAY_SIZE 100000

void fill_array(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }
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
        int temp = array[min_index];
        array[min_index] = array[i];
        array[i] = temp;
    }
}

void benchmark_sort(void (*sort_function)(int*, size_t), int *array, size_t size, const char *sort_name) {
    int *copy_array = malloc(size * sizeof(int));
    if (!copy_array) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    memcpy(copy_array, array, size * sizeof(int));

    clock_t start_time = clock();
    sort_function(copy_array, size);
    clock_t end_time = clock();

    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("%s took %f seconds.\n", sort_name, time_taken);

    free(copy_array);
}

int main() {
    srand((unsigned int)time(NULL));

    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (!array) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    fill_array(array, ARRAY_SIZE);

    printf("Benchmarking sorting algorithms with an array of size %d\n", ARRAY_SIZE);
    
    benchmark_sort(bubble_sort, array, ARRAY_SIZE, "Bubble Sort");
    benchmark_sort(selection_sort, array, ARRAY_SIZE, "Selection Sort");

    free(array);

    return EXIT_SUCCESS;
}