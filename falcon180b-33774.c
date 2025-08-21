//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000
#define NUM_ITERATIONS 10

int main() {
    int *array;
    int i, j;
    double start_time, end_time, elapsed_time;

    // Allocate memory for the array
    array = (int *) malloc(SIZE * sizeof(int));
    if (array == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }

    // Initialize the array with random values
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using quicksort
    for (i = 0; i < NUM_ITERATIONS; i++) {
        start_time = clock();
        quicksort(array, 0, SIZE - 1);
        end_time = clock();
        elapsed_time = (double) (end_time - start_time) / CLOCKS_PER_SEC;
        printf("Iteration %d: %f seconds\n", i + 1, elapsed_time);
    }

    // Free the memory allocated for the array
    free(array);

    return 0;
}

void quicksort(int *array, int low, int high) {
    int i = low, j = high;
    int pivot = array[(low + high) / 2];

    while (i <= j) {
        while (array[i] > pivot) {
            i++;
        }
        while (array[j] < pivot) {
            j--;
        }
        if (i <= j) {
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            i++;
            j--;
        }
    }

    if (low < j) {
        quicksort(array, low, j);
    }
    if (i < high) {
        quicksort(array, i, high);
    }
}