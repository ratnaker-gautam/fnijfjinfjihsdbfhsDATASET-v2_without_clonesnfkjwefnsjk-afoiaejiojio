//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ITERATIONS 1000000
#define ARRAY_SIZE 1000000

int main() {
    int i, j;
    int *array;
    clock_t start, end;
    double cpu_time_used;

    srand(time(NULL));

    // Allocate memory for the array
    array = (int *)malloc(ARRAY_SIZE * sizeof(int));
    if (array == NULL) {
        printf("Memory error\n");
        exit(1);
    }

    // Initialize the array with random values
    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using quicksort
    start = clock();
    for (i = 0; i < NUM_ITERATIONS; i++) {
        quicksort(array, 0, ARRAY_SIZE - 1);
    }
    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("Time taken for sorting: %lf seconds\n", cpu_time_used);

    free(array);
    return 0;
}

// Quicksort function
void quicksort(int arr[], int low, int high) {
    int i = low, j = high;
    int tmp;
    int pivot = arr[(low + high) / 2];

    /* partition */
    while (i <= j) {
        while (arr[i] < pivot)
            i++;
        while (arr[j] > pivot)
            j--;
        if (i <= j) {
            tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }

    /* recursion */
    if (low < j)
        quicksort(arr, low, j);
    if (i < high)
        quicksort(arr, i, high);
}