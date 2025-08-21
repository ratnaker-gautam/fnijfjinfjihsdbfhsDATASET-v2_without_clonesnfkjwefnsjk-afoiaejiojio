//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ITERATIONS 1000000

int main() {
    int i, j;
    clock_t start_time, end_time;

    // Initialize array
    int arr[NUM_ITERATIONS];
    for (i = 0; i < NUM_ITERATIONS; i++) {
        arr[i] = i;
    }

    // Sort array using bubble sort
    for (i = 0; i < NUM_ITERATIONS - 1; i++) {
        for (j = 0; j < NUM_ITERATIONS - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Measure time taken to sort array
    start_time = clock();
    for (i = 0; i < NUM_ITERATIONS - 1; i++) {
        for (j = 0; j < NUM_ITERATIONS - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    end_time = clock();

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < NUM_ITERATIONS; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate time taken to sort array
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Time taken to sort array: %.6f seconds\n", time_taken);

    return 0;
}