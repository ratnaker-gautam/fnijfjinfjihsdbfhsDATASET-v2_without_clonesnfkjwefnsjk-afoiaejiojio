//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_ITER 100

int main() {
    int arr[MAX_SIZE];
    int i, j, n;
    clock_t start, end;

    // Fill array with random numbers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using bubble sort
    for (i = 0; i < MAX_SIZE - 1; i++) {
        for (j = 0; j < MAX_SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Time the sorting process
    start = clock();
    for (n = 0; n < NUM_ITER; n++) {
        for (i = 0; i < MAX_SIZE - 1; i++) {
            for (j = 0; j < MAX_SIZE - i - 1; j++) {
                if (arr[j] > arr[j + 1]) {
                    int temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
    }
    end = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Print time taken for sorting
    printf("Time taken for sorting: %f seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}