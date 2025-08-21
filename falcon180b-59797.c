//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: excited
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define NUM_ITERATIONS 1000000
#define ARRAY_SIZE 1000000

int main() {
    int i, j;
    int *array;
    clock_t start, end;

    srand(time(NULL));

    // Allocate memory for the array
    array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (!array) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    // Initialize the array with random values
    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using bubble sort
    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        for (j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    // Measure the time it takes to sort the array
    start = clock();
    for (i = 0; i < NUM_ITERATIONS; i++) {
        for (j = 0; j < ARRAY_SIZE - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    end = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Calculate and print the time taken to sort the array
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken to sort the array: %lf seconds\n", time_taken);

    // Free the memory allocated for the array
    free(array);

    return 0;
}