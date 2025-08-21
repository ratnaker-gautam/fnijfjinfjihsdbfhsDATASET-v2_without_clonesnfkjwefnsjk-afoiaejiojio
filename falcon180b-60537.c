//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 1000000

int main() {
    int arr[MAX_SIZE];
    int i, j, k, n;
    int temp;
    clock_t start, end;

    // Fill the array with random integers
    srand(time(NULL));
    for (i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    // Sort the array using Bubble Sort
    for (i = 0; i < MAX_SIZE - 1; i++) {
        for (j = 0; j < MAX_SIZE - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // Swap the elements
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    // Measure the time taken for sorting
    start = clock();
    for (k = 0; k < 10; k++) {
        for (i = 0; i < MAX_SIZE - 1; i++) {
            for (j = 0; j < MAX_SIZE - i - 1; j++) {
                if (arr[j] > arr[j + 1]) {
                    // Swap the elements
                    temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
    }
    end = clock();

    // Print the sorted array
    printf("Sorted array:\n");
    for (n = 0; n < MAX_SIZE; n++) {
        printf("%d ", arr[n]);
    }
    printf("\n");

    // Print the time taken for sorting
    printf("Time taken: %f seconds\n", (float)(end - start) / CLOCKS_PER_SEC);

    return 0;
}