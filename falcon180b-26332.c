//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int arr[MAX_SIZE];
    int i, j, n;
    clock_t start, end;

    // Fill the array with random integers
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

    // Measure the time it takes to sort the array
    start = clock();
    for (n = 0; n < 10; n++) {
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
    printf("Sorted array: ");
    for (i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Print the time it took to sort the array
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Time taken to sort the array: %.4f seconds\n", time_taken);

    return 0;
}