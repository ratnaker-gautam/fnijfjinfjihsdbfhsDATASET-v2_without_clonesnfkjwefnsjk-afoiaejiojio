//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int i, j, n, *array;
    double start_time, end_time, elapsed_time;

    srand(time(NULL));

    // Allocate memory for the array
    array = (int *)malloc(MAX_SIZE * sizeof(int));

    if (array == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    // Fill the array with random numbers
    for (i = 0; i < MAX_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Prompt the user for the size of the array to be sorted
    printf("Enter the size of the array to be sorted (<= %d): ", MAX_SIZE);
    scanf("%d", &n);

    // Sort the array using quicksort algorithm
    start_time = clock();
    quicksort(array, 0, n - 1);
    end_time = clock();

    // Calculate the elapsed time
    elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Print the sorted array and elapsed time
    printf("Sorted array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Elapsed time: %.6f seconds\n", elapsed_time);

    // Free the memory allocated for the array
    free(array);

    return 0;
}

void quicksort(int *array, int left, int right) {
    int i = left, j = right;
    int pivot = array[left + (right - left) / 2];

    // Partition the array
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

    // Recursively sort the partitions
    if (left < j) {
        quicksort(array, left, j);
    }
    if (i < right) {
        quicksort(array, i, right);
    }
}