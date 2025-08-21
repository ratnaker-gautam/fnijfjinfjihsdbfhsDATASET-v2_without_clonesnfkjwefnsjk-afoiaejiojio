//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

int main() {
    int i, j, sum = 0;
    double start_time, end_time;

    // Initialize array with random values
    int *array = (int *) malloc(ARRAY_SIZE * sizeof(int));
    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using quicksort algorithm
    quicksort(array, 0, ARRAY_SIZE - 1);

    // Calculate the sum of all elements in the sorted array
    for (i = 0; i < ARRAY_SIZE; i++) {
        sum += array[i];
    }

    // Free memory allocated for the array
    free(array);

    // Print the total sum and execution time
    printf("Total sum: %d\n", sum);

    return 0;
}

void quicksort(int *array, int left, int right) {
    int i = left, j = right;
    int temp;
    int pivot = array[(left + right) / 2];

    // Partition
    while (i <= j) {
        while (array[i] > pivot)
            i++;
        while (array[j] < pivot)
            j--;
        if (i <= j) {
            temp = array[i];
            array[i] = array[j];
            array[j] = temp;
            i++;
            j--;
        }
    }

    // Recursion
    if (left < j)
        quicksort(array, left, j);
    if (i < right)
        quicksort(array, i, right);
}