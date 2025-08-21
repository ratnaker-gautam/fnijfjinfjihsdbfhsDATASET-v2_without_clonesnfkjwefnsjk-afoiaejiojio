//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

void fillArray(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        array[i] = rand() % 100; // Random number between 0 and 99
    }
}

void printArray(int *array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int compare(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

void sortArray(int *array, size_t size) {
    qsort(array, size, sizeof(int), compare);
}

void measureSortingPerformance(int *array, size_t size) {
    clock_t start, end;
    double cpu_time_used;

    start = clock();
    sortArray(array, size);
    end = clock();

    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Sorting took %f seconds to complete\n", cpu_time_used);
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    int *array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    fillArray(array, ARRAY_SIZE);
    
    // Uncomment the line below to print the unsorted array
    // printArray(array, ARRAY_SIZE);

    measureSortingPerformance(array, ARRAY_SIZE);
    
    // Uncomment the line below to print the sorted array
    // printArray(array, ARRAY_SIZE);

    free(array);
    return EXIT_SUCCESS;
}