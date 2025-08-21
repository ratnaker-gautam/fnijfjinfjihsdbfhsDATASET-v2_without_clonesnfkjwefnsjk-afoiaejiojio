//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define REPEAT_COUNT 10

int main() {
    int *arr;
    int i, j, size;
    clock_t start, end;

    // Allocate memory for the array
    arr = malloc(MAX_SIZE * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }

    // Fill the array with random values
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Get the size of the array from the user
    printf("Enter the size of the array (up to %d): ", MAX_SIZE);
    scanf("%d", &size);

    // Sort the array using bubble sort
    for (i = 0; i < size; i++) {
        for (j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Measure the time taken to sort the array
    start = clock();
    for (i = 0; i < REPEAT_COUNT; i++) {
        for (j = 0; j < size; j++) {
            arr[j] = rand() % 100;
        }
        for (j = 0; j < size; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    end = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate the time taken to sort the array
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken to sort the array: %.2f seconds\n", time_taken);

    // Free the memory allocated for the array
    free(arr);

    return 0;
}