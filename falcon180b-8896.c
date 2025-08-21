//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main(int argc, char *argv[]) {
    int i, j, k;
    int *array;
    int size;
    double start_time, end_time;

    // Allocate memory for array
    array = (int *) malloc(MAX_SIZE * sizeof(int));

    // Initialize array with random values
    for (i = 0; i < MAX_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Prompt user for array size
    printf("Enter array size (up to %d): ", MAX_SIZE);
    scanf("%d", &size);

    // Sort array using quicksort algorithm
    start_time = clock();
    quicksort(array, 0, size - 1);
    end_time = clock();

    // Print sorted array
    printf("Sorted array: ");
    for (i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Free memory allocated for array
    free(array);

    return 0;
}

// Quicksort algorithm
void quicksort(int *array, int left, int right) {
    int i = left, j = right;
    int pivot = array[(left + right) / 2];

    // Partition
    while (i <= j) {
        while (array[i] > pivot)
            i++;
        while (array[j] < pivot)
            j--;
        if (i <= j) {
            int temp = array[i];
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