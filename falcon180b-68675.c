//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000000

int main() {
    int *arr;
    int i;
    clock_t start, end;

    // Allocate memory for array
    arr = (int*)malloc(sizeof(int) * SIZE);
    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    // Initialize array with random values
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array
    start = clock();
    for (i = 0; i < SIZE - 1; i++) {
        for (int j = 0; j < SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    end = clock();

    // Calculate time taken for sorting
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Print sorted array
    printf("Sorted array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Free memory allocated for array
    free(arr);

    return 0;
}