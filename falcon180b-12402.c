//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define ITERATIONS 1000

int main() {
    int *array;
    int i, j, k;
    clock_t start, end;

    // Allocate memory for the array
    array = (int *)malloc(SIZE * sizeof(int));

    if (array == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // Fill the array with random numbers
    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using bubble sort
    for (i = 0; i < SIZE - 1; i++) {
        for (j = 0; j < SIZE - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    // Measure the time it takes to sort the array
    start = clock();
    for (k = 0; k < ITERATIONS; k++) {
        for (i = 0; i < SIZE - 1; i++) {
            for (j = 0; j < SIZE - i - 1; j++) {
                if (array[j] > array[j + 1]) {
                    int temp = array[j];
                    array[j] = array[j + 1];
                    array[j + 1] = temp;
                }
            }
        }
    }
    end = clock();

    printf("Time taken to sort the array: %ld milliseconds\n", (end - start) / (CLOCKS_PER_SEC / 1000));

    // Free the memory allocated for the array
    free(array);

    return 0;
}