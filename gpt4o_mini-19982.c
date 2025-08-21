//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000

void fill_array(int *array, int size) {
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100; // Fill with random numbers from 0 to 99
    }
}

void sort_array(int *array, int size) {
    // Simple bubble sort for demonstration purposes
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

void print_array(int *array, int size) {
    for (int i = 0; i < size && i < 10; i++) {  // Print the first 10 elements
        printf("%d ", array[i]);
    }
    printf("\n");
}

void benchmark_sort(int *array, int size) {
    clock_t start, end;
    double cpu_time_used;
    
    start = clock();
    sort_array(array, size);
    end = clock();
    
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
    
    printf("Sorting completed in %f seconds.\n", cpu_time_used);
}

int main() {
    // Retro-style banner
    printf("*************************************\n");
    printf("*                                   *\n");
    printf("*      C SORTING BENCHMARK v1.0    *\n");
    printf("*                                   *\n");
    printf("*************************************\n");

    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    // Seed the random number generator
    srand(time(NULL));

    printf("Filling the array with random numbers...\n");
    fill_array(array, ARRAY_SIZE);
    
    printf("First 10 elements before sorting:\n");
    print_array(array, ARRAY_SIZE);
    
    benchmark_sort(array, ARRAY_SIZE);

    printf("First 10 elements after sorting:\n");
    print_array(array, ARRAY_SIZE);

    free(array);
    printf("Memory freed, program completed successfully.\n");
    
    return 0;
}