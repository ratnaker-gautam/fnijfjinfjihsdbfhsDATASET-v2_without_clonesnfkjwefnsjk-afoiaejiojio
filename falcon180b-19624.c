//Falcon-180B DATASET v1.0 Category: Sorting ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000000

int main() {
    int arr[SIZE];
    int i, j, temp;
    clock_t start, end;

    srand(time(NULL));

    // Initialize array with random values
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Print unsorted array
    printf("Unsorted Array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Start timer
    start = clock();

    // Sorting algorithm
    for (i = 0; i < SIZE - 1; i++) {
        for (j = 0; j < SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Print sorted array
    printf("Sorted Array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // End timer
    end = clock();

    // Calculate time taken for sorting
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Time taken for sorting: %lf seconds\n", time_taken);

    return 0;
}