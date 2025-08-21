//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int main() {
    int *array;
    int i, j;
    double start, end;

    // Allocate memory for the array
    array = (int *) malloc(SIZE * sizeof(int));
    if (array == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // Initialize the array with random values
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using quicksort
    start = clock();
    for (i = 0; i < SIZE - 1; i++) {
        for (j = i + 1; j < SIZE; j++) {
            if (array[i] > array[j]) {
                int temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
    end = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Print the execution time
    printf("Execution time: %.2f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    // Free the memory allocated for the array
    free(array);

    return 0;
}