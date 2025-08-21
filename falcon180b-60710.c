//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int *array;
    int size;

    // Allocate memory for the array
    array = malloc(MAX_SIZE * sizeof(int));
    if (array == NULL) {
        printf("Error: Could not allocate memory for array!\n");
        exit(1);
    }

    // Prompt the user for the array size
    printf("Enter the size of the array (up to %d): ", MAX_SIZE);
    scanf("%d", &size);

    // Initialize the array with random values
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    // Sort the array using quicksort
    quicksort(array, 0, size - 1);

    // Print the sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    // Free the memory allocated for the array
    free(array);

    return 0;
}

// Quicksort function
void quicksort(int *array, int low, int high) {
    int pivot = partition(array, low, high);

    if (low < pivot - 1) {
        quicksort(array, low, pivot - 1);
    }

    if (pivot < high) {
        quicksort(array, pivot, high);
    }
}

// Partition function
int partition(int *array, int low, int high) {
    int pivot = array[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (array[j] < pivot) {
            i++;
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }

    int temp = array[i + 1];
    array[i + 1] = array[high];
    array[high] = temp;

    return i + 1;
}