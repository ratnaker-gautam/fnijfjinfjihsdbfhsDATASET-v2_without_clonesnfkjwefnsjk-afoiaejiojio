//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int main(int argc, char *argv[]) {
    int *array;
    int i;
    clock_t start, end;

    // Allocate memory for the array
    array = (int *)malloc(SIZE * sizeof(int));

    // Initialize the array with random numbers
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using quicksort
    start = clock();
    quicksort(array, 0, SIZE - 1);
    end = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Print the time taken to sort the array
    printf("Time taken: %lf seconds\n", ((double) (end - start)) / CLOCKS_PER_SEC);

    // Free the memory allocated for the array
    free(array);

    return 0;
}

// Quicksort function
void quicksort(int *arr, int left, int right) {
    int i, j, pivot, temp;

    if (left < right) {
        pivot = partition(arr, left, right);

        quicksort(arr, left, pivot - 1);
        quicksort(arr, pivot + 1, right);
    }
}

// Partition function
int partition(int *arr, int left, int right) {
    int pivot = arr[right];
    int i = left - 1;

    for (int j = left; j <= right - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[right];
    arr[right] = temp;

    return i + 1;
}