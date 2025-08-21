//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ITERATIONS 1000000
#define ARRAY_SIZE 1000000

int main(int argc, char *argv[]) {
    int i, j;
    int *array;
    clock_t start_time, end_time;

    srand(time(NULL));

    // Allocate memory for the array
    array = (int *) malloc(ARRAY_SIZE * sizeof(int));

    if (array == NULL) {
        printf("Error: Could not allocate memory for the array.\n");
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
    start_time = clock();
    for (i = 0; i < NUM_ITERATIONS; i++) {
        for (j = 0; j < ARRAY_SIZE - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    end_time = clock();

    printf("Time taken to sort the array: %f seconds\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

    // Free the memory allocated for the array
    free(array);

    return 0;
}