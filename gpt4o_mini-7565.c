//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000
#define REPEAT_COUNT 10

void generate_random_array(int *array, size_t size) {
    for(size_t i = 0; i < size; i++) {
        array[i] = rand() % 10000; // Random numbers between 0 and 9999
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int *array, size_t size) {
    for(size_t i = 0; i < size - 1; i++) {
        for(size_t j = 0; j < size - i - 1; j++) {
            if(array[j] > array[j + 1]) {
                swap(&array[j], &array[j + 1]);
            }
        }
    }
}

void selection_sort(int *array, size_t size) {
    for(size_t i = 0; i < size - 1; i++) {
        size_t min_index = i;
        for(size_t j = i + 1; j < size; j++) {
            if(array[j] < array[min_index]) {
                min_index = j;
            }
        }
        swap(&array[i], &array[min_index]);
    }
}

void insertion_sort(int *array, size_t size) {
    for(size_t i = 1; i < size; i++) {
        int key = array[i];
        size_t j = i - 1;

        while (j != (size_t)-1 && array[j] > key) {
            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
}

double benchmark_sort(void (*sort_function)(int *, size_t), int *array, size_t size) {
    clock_t start = clock();
    sort_function(array, size);
    clock_t end = clock();
    return (double)(end - start) / CLOCKS_PER_SEC; // Time in seconds
}

void run_benchmarks() {
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if(array == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }

    printf("Benchmarking sorting algorithms...\n");

    for(int i = 0; i < REPEAT_COUNT; i++) {
        generate_random_array(array, ARRAY_SIZE);
        int *array_copy = malloc(ARRAY_SIZE * sizeof(int));
        if(array_copy == NULL) {
            perror("Failed to allocate memory for array copy");
            free(array);
            exit(EXIT_FAILURE);
        }

        // Bubble Sort
        memcpy(array_copy, array, ARRAY_SIZE * sizeof(int));
        double bubble_time = benchmark_sort(bubble_sort, array_copy, ARRAY_SIZE);
        printf("Bubble Sort Time: %.6f seconds\n", bubble_time);

        // Selection Sort
        memcpy(array_copy, array, ARRAY_SIZE * sizeof(int));
        double selection_time = benchmark_sort(selection_sort, array_copy, ARRAY_SIZE);
        printf("Selection Sort Time: %.6f seconds\n", selection_time);

        // Insertion Sort
        memcpy(array_copy, array, ARRAY_SIZE * sizeof(int));
        double insertion_time = benchmark_sort(insertion_sort, array_copy, ARRAY_SIZE);
        printf("Insertion Sort Time: %.6f seconds\n", insertion_time);

        free(array_copy);
    }

    free(array);
}

int main() {
    srand((unsigned int)time(NULL)); // Seed random number generator
    run_benchmarks();
    return 0;
}