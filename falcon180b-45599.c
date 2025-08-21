//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main(int argc, char *argv[]) {
    int i, j, n, *arr;
    double elapsed_time;

    // Allocate memory for the array
    arr = (int *) malloc(MAX_SIZE * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory.\n");
        exit(1);
    }

    // Initialize the array with random values
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using quicksort
    elapsed_time = -difftime(time(NULL), time(NULL));
    quicksort(arr, 0, MAX_SIZE - 1);
    elapsed_time += difftime(time(NULL), time(NULL));

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Free the allocated memory
    free(arr);

    return 0;
}

// Quicksort algorithm
void quicksort(int *arr, int left, int right) {
    int i, j, pivot, temp;

    if (left >= right) {
        return;
    }

    pivot = arr[(left + right) / 2];
    i = left;
    j = right;

    while (i <= j) {
        while (arr[i] > pivot) {
            i++;
        }
        while (arr[j] < pivot) {
            j--;
        }
        if (i <= j) {
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    quicksort(arr, left, j);
    quicksort(arr, i, right);
}